#!/usr/bin/env bash
# PionLT replay launcher (run from anywhere; requires jcache on PATH and /group/c-pionlt/hcana).
# Usage:
#   ./replay.sh prod 16433 10000
#   ./replay.sh helicity 16433 10000
#   ./replay.sh prod runs.txt -1
#   ./replay.sh helicity runs.txt 10000
# Run-list: one run number per line; blank lines and # comments allowed.
# Last argument = maximum raw event number (-1 for the complete run); default 10000.
# The launcher stages missing CODA files with jcache, then runs the full replay
# (which includes scaler processing). Macros accept (run, maxEvents).
set -Eeuo pipefail

# ---------------- CONFIGURATION ----------------
REPLAY_DIR="${REPLAY_DIR:-/group/c-pionlt/USERS/${USER}/hallc_replay_lt}"
MSS_DIR="/mss/hallc/c-pionlt/raw"
CACHE_DIR="/cache/hallc/c-pionlt/raw"

SCALER_MACRO="SCRIPTS/COIN/SCALERS/replay_coin_scalers.C"
BCM_DIR="PARAM/HMS/BCM/CALIB"
BCM_HEEP_DIR="$BCM_DIR/BCM_PionLT"

PROD_MACRO="UTIL_PION/scripts/replay/PionLT/FullReplay_PionLT_Phys_Prod.C"
HEL_MACRO="SCRIPTS/COIN/PRODUCTION/PionLT_REPLAY/FullReplay_PionLT_Phys_Prod_Helicity.C"
HEEP_MACRO="SCRIPTS/COIN/PRODUCTION/PionLT_REPLAY/FullReplay_PionLT_HeeP_Coin.C"
# -----------------------------------------------

usage() { sed -n '2,10p' "$0" | sed 's/^# *//'; exit 2; }
[[ $# -ge 2 && $# -le 3 ]] || usage
mode="${1,,}"; input="$2"; maxevents="${3:-10000}"
case "$mode" in
  prod) fullmacro="$PROD_MACRO" ;;
  heep) fullmacro="$HEEP_MACRO" ;;
  'prod helicity'|prod_helicity|helicity) fullmacro="$HEL_MACRO" ;;
  *) echo "ERROR: Mode must be 'prod' or 'prod helicity'." >&2; usage ;;
esac
[[ "$maxevents" =~ ^(-1|[1-9][0-9]*)$ ]] || { echo 'ERROR: maxEvents must be -1 or a positive integer.' >&2; exit 2; }
HCANA="/group/c-pionlt/hcana"
[[ -x "$HCANA" ]] || { echo "ERROR: $HCANA not found or not executable" >&2; exit 1; }
[[ -d "$REPLAY_DIR" ]] || { echo "ERROR: Replay directory not found: $REPLAY_DIR" >&2; exit 1; }
# Resolve a run-list relative to the invoking directory, before changing directory.
if [[ ! "$input" =~ ^[0-9]+$ && -f "$input" ]]; then input="$(realpath "$input")"; fi
cd "$REPLAY_DIR"
[[ -f "$fullmacro" ]] || { echo "ERROR: Replay macro missing: $fullmacro" >&2; exit 1; }
mkdir -p cache ROOTfiles/Analysis/PionLT REPORT_OUTPUT/Analysis/PionLT REPORT_OUTPUT/Scalers/PionLT
mkdir -p ROOTfiles/Analysis/HeeP

runs=()
if [[ "$input" =~ ^[0-9]+$ ]]; then
  runs=("$input")
elif [[ -f "$input" ]]; then
  while IFS= read -r line || [[ -n "$line" ]]; do
    line="${line%%#*}"; line="${line//[$'\t\r ']/}"
    [[ -z "$line" ]] && continue
    [[ "$line" =~ ^[0-9]+$ ]] || { echo "ERROR: Invalid run number '$line' in $input" >&2; exit 2; }
    runs+=("$line")
  done < "$input"
else
  echo "ERROR: '$input' is neither a run number nor an existing run-list file." >&2; exit 2
fi
((${#runs[@]})) || { echo 'ERROR: Run list contains no runs.' >&2; exit 2; }

stage_run() {
  local run="$1" raw="shms_all_${1}.dat" source="$CACHE_DIR/shms_all_${1}.dat" target="cache/shms_all_${1}.dat"
  if [[ -s "$target" ]]; then echo "Raw file ready: $target"; return; fi
  if [[ ! -s "$source" ]]; then
    command -v jcache >/dev/null || { echo 'ERROR: jcache not found.' >&2; return 1; }
    echo "Not cached: $source"
    echo "Requesting from MSS: $MSS_DIR/$raw"
    jcache get "$MSS_DIR/$raw"
    if [[ ! -s "$source" ]]; then
      echo "NOT STAGED YET: $source" >&2
      echo 'Run this launcher again once the JLab cache request completes.' >&2
      return 1
    fi
  fi
  if [[ -e "$target" || -L "$target" ]]; then
    echo "ERROR: $target already exists but is empty or broken; inspect it first." >&2; return 1
  fi
  ln -s "$source" "$target"
  echo "Linked $target -> $source"
}

prepare_bcm() {
    local run="$1"
    local scaler_file="$REPLAY_DIR/ROOTfiles/Scalers/coin_replay_scalers_${run}_-1.root"
    local bcm_file="$REPLAY_DIR/$BCM_DIR/bcmcurrent_${run}.param"
    local heep_bcm_file="$REPLAY_DIR/$BCM_HEEP_DIR/bcmcurrent_${run}.param"

    mkdir -p ROOTfiles/Scalers "$BCM_DIR" "$BCM_HEEP_DIR" || return 1

    # Generate BCM parameters if missing
    if [[ ! -s "$bcm_file" && ! -s "$heep_bcm_file" ]]; then

        # Replay scalers for the entire run
        if [[ ! -s "$scaler_file" ]]; then
            echo "Running scaler replay for $run"

            "$HCANA" -l -b -q \
                "${SCALER_MACRO}(${run},-1)" || return 1
        else
            echo "Scaler ROOT file already exists."
        fi

        if [[ ! -s "$scaler_file" ]]; then
            echo "ERROR: Scaler ROOT file missing."
            return 1
        fi

        echo "Generating BCM parameters for $run"

        (
            cd "$REPLAY_DIR/CALIBRATION/bcm_current_map" || exit 1

            rm -f "bcmcurrent_${run}.param"

            root -b -l <<EOF
.L ScalerCalib.C
.x run.C("${scaler_file}")
.q
EOF

            [[ -s "bcmcurrent_${run}.param" ]] || exit 1

            mv "bcmcurrent_${run}.param" "$bcm_file"
        ) || return 1
    fi

    # Ensure BCM file is available in both locations
    if [[ ! -s "$bcm_file" ]]; then
        cp "$heep_bcm_file" "$bcm_file" || return 1
    fi

    if [[ ! -s "$heep_bcm_file" ]]; then
        cp "$bcm_file" "$heep_bcm_file" || return 1
    fi

    echo "BCM parameters ready for run $run"
}

run_macro() {
    local macro="$1" run="$2" label="$3"

    echo "---- $label, run $run (maxEvents=$maxevents) ----"

    if [[ "$mode" == "heep" ]]; then
        local outfile="ROOTfiles/Analysis/HeeP/PionLT_HeePCoin_nooffset_${run}_${maxevents}.root"

        if [[ -e "$outfile" || -L "$outfile" ]]; then
            echo "Removing existing ROOT file: $outfile"
            rm -f -- "$outfile" || return 1
        fi
    fi

    "$HCANA" -l -b -q "${macro}(${run},${maxevents})"
}

failed=0

for run in "${runs[@]}"; do
    echo
    echo "========== Run $run | $mode =========="

    if ! stage_run "$run"; then
        ((failed+=1))
        continue
    fi

    if ! prepare_bcm "$run"; then
        echo "ERROR: BCM preparation failed for $run"
        ((failed+=1))
        continue
    fi

    if ! run_macro "$fullmacro" "$run" 'Full replay'; then
        ((failed+=1))
    fi
done

if ((failed)); then
    echo "Completed with $failed unsuccessful run(s)."
    exit 1
fi

echo "All requested runs completed."
