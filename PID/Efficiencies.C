#include "TString.h"
#include "TStyle.h"
#include "TFile.h"
#include "TCanvas.h"
#include "TGraphErrors.h"
#include "TLatex.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <cmath>

using namespace std;

struct ReportValues {
    int runNumber = 0;
    map<string, double> value;
    map<string, double> error;
};

static string Trim(const string& s)
{
    size_t first = s.find_first_not_of(" \t");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t");
    return s.substr(first, last - first + 1);
}

static ReportValues ParseReportFile(const TString& filename, int runNumber)
{
    ReportValues rpt;
    rpt.runNumber = runNumber;

    ifstream file(filename.Data());
    if (!file.is_open()) {
        cout << "Could not open report file: " << filename << endl;
        return rpt;
    }

    string line;
    while (getline(file, line)) {
        size_t colonPos = line.find(':');
        if (colonPos == string::npos) continue;

        string key = Trim(line.substr(0, colonPos));
        string rest = Trim(line.substr(colonPos + 1));

        if (key.empty() || rest.empty()) continue;

        size_t pmPos = rest.find("+-");
        if (pmPos != string::npos) {
            string valStr = Trim(rest.substr(0, pmPos));
            string errStr = Trim(rest.substr(pmPos + 2));

            stringstream sv(valStr), se(errStr);
            double val = 0.0, err = 0.0;

            if (sv >> val) rpt.value[key] = val;
            if (se >> err) rpt.error[key] = err;
        }
        else {
            stringstream ss(rest);
            double val = 0.0;
            if (ss >> val) rpt.value[key] = val;
        }
    }

    file.close();
    return rpt;
}

void Efficiencies()
{
    TString pathIn  = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/REPORT_OUTPUT/Analysis/PionLT";
    TString pathOut = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/HISTOGRAMS";
    gStyle->SetOptStat(0);

    int runList[]  = {16421, 16422, 16423, 16424, 16425, 16426, 16427, 16428, 16429, 16430, 16433, 16434, 16435, 16439, 16440, 16441, 16442, 16443, 16444};
    int runList2[] = {16418, 16419, 16420};

    vector<ReportValues> prodReports;
    vector<ReportValues> dummyReports;

    for (size_t i = 0; i < sizeof(runList)/sizeof(int); i++) {
        int run = runList[i];
        TString fname = Form("%s/PionLT_replay_coin_production_%d_-1.report", pathIn.Data(), run);
        prodReports.push_back(ParseReportFile(fname, run));
    }

    for (size_t i = 0; i < sizeof(runList2)/sizeof(int); i++) {
        int run = runList2[i];
        TString fname = Form("%s/PionLT_replay_coin_production_%d_-1.report", pathIn.Data(), run);
        dummyReports.push_back(ParseReportFile(fname, run));
    }



    // Change depending on what runs you want to analyse
    // -----------------------------------------------------
    auto report_var = dummyReports;
    // -----------------------------------------------------


    // Style
    gStyle->SetPalette(kRainBow);
    gStyle->SetCanvasPreferGL(kTRUE);
    gStyle->SetOptFit(1);
    gStyle->SetTitleSize(.05, "xyz");
    gStyle->SetTitleOffset(1.4, "xy");
    gStyle->SetLabelSize(.05, "xyz");
    gStyle->SetPadTopMargin(0.12);
    gStyle->SetPadBottomMargin(0.15);
    gStyle->SetPadRightMargin(0.15);
    gStyle->SetPadLeftMargin(0.15);

    // Cuts
    TString phodo = "P.hod.goodstarttime == 1";
    TString pdp   = "P.gtr.dp > -10 && P.gtr.dp < 20";
    TString pth   = "abs(P.gtr.th) < 0.06";
    TString pph   = "abs(P.gtr.ph) < 0.04";
    TString hhodo = "H.hod.goodstarttime == 1";
    TString hdp   = "abs(H.gtr.dp) < 8";
    TString hth   = "abs(H.gtr.th) < 0.08";
    TString hph   = "abs(H.gtr.ph) < 0.045";
    TString ct    = "abs(CTime.ePiCoinTime_ROC1-0.881) < 2.0";
    TString rf    = "RFTime.SHMS_RFtimeDist > 1.4 && RFTime.SHMS_RFtimeDist < 3.2";
    TString aero  = "P.aero.npeSum > 0.2";
    TString hcal  = "H.cal.etottracknorm > 0.6";
    TString hcer  = "H.cer.npeSum > 2.0";

    TString accept = "1";
    accept += " && " + phodo + " && " + hhodo + " && " + pdp;
    accept += " && " + pth  + " && " + pph   + " && " + hdp;
    accept += " && " + hth  + " && " + hph;

    TString allCuts = "1";
    allCuts += " && " + accept + " && " + rf + " && " + ct;
    allCuts += " && " + hcal  + " && " + hcer + " && " + aero;

    // HMS tracking efficiency
    auto c_eff_hms = new TCanvas("c_eff_hms", "HMS Efficiencies", 700, 500);
    c_eff_hms->SetGrid();

    auto g_eff_hms = new TGraphErrors();
    g_eff_hms->SetTitle("HMS Tracking Efficiency;HMS EL-REAL Trigger Rate [kHz];HMS_Elec_SING_TRACK_EFF");
    g_eff_hms->SetMarkerColor(kRed);
    g_eff_hms->SetMarkerStyle(20);
    g_eff_hms->SetMarkerSize(1.0);

    double hmsSum = 0.0;
    double hmsErr2Sum = 0.0;

    int hmsPoint = 0;
    for (auto& rpt : report_var) {
        string xKey = "PLT_HMS_EL-REAL_Trigger_Rate";
        string yKey = "PLT_HMS_Elec_SING_TRACK_EFF";

        auto itX = rpt.value.find(xKey);
        auto itY = rpt.value.find(yKey);
        if (itX != rpt.value.end() && itY != rpt.value.end()) {
            double x    = itX->second;
            double y    = itY->second;
            auto itXe   = rpt.error.find(xKey);
            auto itYe   = rpt.error.find(yKey);
            double xErr = (itXe != rpt.error.end()) ? itXe->second : 0.0;
            double yErr = (itYe != rpt.error.end()) ? itYe->second : 0.0;

            g_eff_hms->SetPoint(hmsPoint, x, y);
            g_eff_hms->SetPointError(hmsPoint, xErr, yErr);
            hmsSum += y;
            hmsErr2Sum += yErr * yErr;
            hmsPoint++;
        } else {
            cout << "Run " << rpt.runNumber << " missing HMS keys." << endl;
        }
    }

    double hmsAvg = hmsSum / hmsPoint;
    double hmsAvgErr = sqrt(hmsErr2Sum) / hmsPoint;

    cout << "Average HMS tracking efficiency = "
         << hmsAvg << " +/- " << hmsAvgErr << endl; 

    g_eff_hms->GetYaxis()->SetRangeUser(0.99, 1.00);
    g_eff_hms->Draw("AP");
    c_eff_hms->Update();

    // SHMS tracking efficiency
    auto c_eff_shms = new TCanvas("c_eff_shms", "SHMS Efficiencies", 700, 500);
    c_eff_shms->SetGrid();

    auto g_eff_shms = new TGraphErrors();
    g_eff_shms->SetTitle("SHMS Tracking Efficiency;SHMS 3/4 Trigger Rate [kHz];SHMS_Pion_SING_TRACK_EFF");
    g_eff_shms->SetMarkerColor(kBlue);
    g_eff_shms->SetMarkerStyle(20);
    g_eff_shms->SetMarkerSize(1.0);

    double shmsSum = 0.0;
    double shmsErr2Sum = 0.0;

    int shmsPoint = 0;
    for (auto& rpt : report_var) {
        string xKey = "PLT_SHMS_3/4_Trigger_Rate";
        string yKey = "PLT_SHMS_Pion_SING_TRACK_EFF";

        auto itX = rpt.value.find(xKey);
        auto itY = rpt.value.find(yKey);
        if (itX != rpt.value.end() && itY != rpt.value.end()) {
            double x    = itX->second;
            double y    = itY->second;
            auto itXe   = rpt.error.find(xKey);
            auto itYe   = rpt.error.find(yKey);
            double xErr = (itXe != rpt.error.end()) ? itXe->second : 0.0;
            double yErr = (itYe != rpt.error.end()) ? itYe->second : 0.0;

            g_eff_shms->SetPoint(shmsPoint, x, y);
            g_eff_shms->SetPointError(shmsPoint, xErr, yErr);
            shmsSum += y;
            shmsErr2Sum += yErr * yErr;
            shmsPoint++;
        } else {
            cout << "Run " << rpt.runNumber << " missing SHMS keys." << endl;
        }
    }

    double shmsAvg = shmsSum / shmsPoint;
    double shmsAvgErr = sqrt(shmsErr2Sum) / shmsPoint;
    
    cout << "Average SHMS tracking efficiency = "
         << shmsAvg << " +/- " << shmsAvgErr << endl;

    g_eff_shms->GetYaxis()->SetRangeUser(0.985, 0.995);
    g_eff_shms->Draw("AP");
    c_eff_shms->Update();



    // HMS detector efficiencies (separate canvases)

    // HMS Cerenkov efficiency
    auto c_eff_hms_cer = new TCanvas("c_eff_hms_cer",
            "HMS Cerenkov Efficiency",
            700, 500);
    c_eff_hms_cer->SetGrid();

    auto g_eff_hms_cer = new TGraphErrors();
    g_eff_hms_cer->SetTitle("HMS Cerenkov Efficiency;HMS S1X HODO Rate [kHz];HMS_Cer_COIN_Elec_Eff");
    g_eff_hms_cer->SetMarkerColor(kRed);
    g_eff_hms_cer->SetLineColor(kBlack);
    g_eff_hms_cer->SetMarkerStyle(20);
    g_eff_hms_cer->SetMarkerSize(1.0);

    double cerSum = 0.0;
    double cerErr2Sum = 0.0;
    double cerWeightedSum = 0.0;
    double cerWeightSum = 0.0;

    int cerPoint = 0;
    for (auto& rpt : report_var) {
    string xKey = "PLT_HMS_Hodoscope_S1X_Rate";
    string yKey = "PLT_HMS_Cer_COIN_Elec_Eff";

    auto itX = rpt.value.find(xKey);
    auto itY = rpt.value.find(yKey);

    if (itX != rpt.value.end() && itY != rpt.value.end()) {
    double x = itX->second;
    double y = itY->second;

    auto itYe = rpt.error.find(yKey);
    double yErr = (itYe != rpt.error.end()) ? itYe->second : 0.0;

    g_eff_hms_cer->SetPoint(cerPoint, x, y);
    g_eff_hms_cer->SetPointError(cerPoint, 0.0, yErr);

    cerSum += y;
    cerErr2Sum += yErr * yErr;

    if (yErr > 0.0) {
    double w = 1.0 / (yErr * yErr);
    cerWeightedSum += w * y;
    cerWeightSum += w;
    }

    cerPoint++;
    } else {
    cout << "Run " << rpt.runNumber << " missing HMS Cerenkov keys." << endl;
    }
    }

    double cerMeanAvg = cerSum / cerPoint;
    double cerMeanAvgErr = sqrt(cerErr2Sum) / cerPoint;
    double cerWtAvg = cerWeightedSum / cerWeightSum;
    double cerWtAvgErr = sqrt(1.0 / cerWeightSum);

    g_eff_hms_cer->GetYaxis()->SetRangeUser(0.65, 0.75);
    g_eff_hms_cer->Draw("AP");

    cout << "WtAvg_HMS_Cer_Eff = " << cerWtAvg << " +/- " << cerWtAvgErr << endl;
    cout << "MeanAvg_HMS_Cer_Eff = " << cerMeanAvg << " +/- " << cerMeanAvgErr << endl;

    c_eff_hms_cer->Update();


    // HMS Calorimeter efficiency
    auto c_eff_hms_cal = new TCanvas("c_eff_hms_cal",
            "HMS Calorimeter Efficiency",
            700, 500);
    c_eff_hms_cal->SetGrid();

    auto g_eff_hms_cal = new TGraphErrors();
    g_eff_hms_cal->SetTitle("HMS Calorimeter Efficiency;HMS S1X HODO Rate [kHz];HMS_Cal_COIN_Elec_Eff");
    g_eff_hms_cal->SetMarkerColor(kRed);
    g_eff_hms_cal->SetLineColor(kBlack);
    g_eff_hms_cal->SetMarkerStyle(20);
    g_eff_hms_cal->SetMarkerSize(1.0);

    double calSum = 0.0;
    double calErr2Sum = 0.0;
    double calWeightedSum = 0.0;
    double calWeightSum = 0.0;

    int calPoint = 0;
    for (auto& rpt : report_var) {
    string xKey = "PLT_HMS_Hodoscope_S1X_Rate";
    string yKey = "PLT_HMS_Cal_COIN_Elec_Eff";

    auto itX = rpt.value.find(xKey);
    auto itY = rpt.value.find(yKey);

    if (itX != rpt.value.end() && itY != rpt.value.end()) {
    double x = itX->second;
    double y = itY->second;

    auto itYe = rpt.error.find(yKey);
    double yErr = (itYe != rpt.error.end()) ? itYe->second : 0.0;

    g_eff_hms_cal->SetPoint(calPoint, x, y);
    g_eff_hms_cal->SetPointError(calPoint, 0.0, yErr);

    calSum += y;
    calErr2Sum += yErr * yErr;

    if (yErr > 0.0) {
    double w = 1.0 / (yErr * yErr);
    calWeightedSum += w * y;
    calWeightSum += w;
    }

    calPoint++;
    } else {
    cout << "Run " << rpt.runNumber << " missing HMS Calorimeter keys." << endl;
    }
    }

    double calMeanAvg = calSum / calPoint;
    double calMeanAvgErr = sqrt(calErr2Sum) / calPoint;
    double calWtAvg = calWeightedSum / calWeightSum;
    double calWtAvgErr = sqrt(1.0 / calWeightSum);

    g_eff_hms_cal->GetYaxis()->SetRangeUser(0.935, 0.954);
    g_eff_hms_cal->Draw("AP");

    cout << "WtAvg_HMS_Cal_Eff = " << calWtAvg << " +/- " << calWtAvgErr << endl;
    cout << "MeanAvg_HMS_Cal_Eff = " << calMeanAvg << " +/- " << calMeanAvgErr << endl;

    c_eff_hms_cal->Update();



    // Hodoscope efficiency 
    auto c_eff_hms_hod = new TCanvas("c_eff_hms_hod",
            "HMS Hodoscope Efficiency",
            700, 500);
    c_eff_hms_hod->SetGrid();

    auto g_eff_hms_hod = new TGraphErrors();
    g_eff_hms_hod->SetTitle("HMS Hodoscope Efficiency;HMS EL-REAL Trigger Rate [kHz];HMS_Hod_3_of_4_EFF");
    g_eff_hms_hod->SetMarkerColor(kRed);
    g_eff_hms_hod->SetLineColor(kBlack);
    g_eff_hms_hod->SetMarkerStyle(20);
    g_eff_hms_hod->SetMarkerSize(1.0);

    double hodSum = 0.0;
    double hodErr2Sum = 0.0;
    double hodWeightedSum = 0.0;
    double hodWeightSum = 0.0;

    int hodPoint = 0;

    for (auto& rpt : report_var) {
        string xKey = "PLT_HMS_EL-REAL_Trigger_Rate";
        string yKey = "PLT_HMS_Hodo_3_of_4_EFF";

        // Approximate denominator for binomial uncertainty
        string nKey = "PLT_HMS_Elec_Coin_Trk_Should";

        auto itX = rpt.value.find(xKey);
        auto itY = rpt.value.find(yKey);
        auto itN = rpt.value.find(nKey);

        if (itX != rpt.value.end() && itY != rpt.value.end()) {
            double x = itX->second;
            double y = itY->second;

            double yErr = 0.0;

            // Use report error if it exists
            auto itYe = rpt.error.find(yKey);
            if (itYe != rpt.error.end() && itYe->second > 0.0) {
                yErr = itYe->second;
            }
            // Otherwise estimate from binomial statistics
            else if (itN != rpt.value.end() && itN->second > 0.0) {
                double N = itN->second;
                yErr = sqrt(y * (1.0 - y) / N);
            }
            else {
                cout << "Run " << rpt.runNumber
                    << " missing denominator for HMS hodoscope error estimate."
                    << endl;
            }

            g_eff_hms_hod->SetPoint(hodPoint, x, y);
            g_eff_hms_hod->SetPointError(hodPoint, 0.0, yErr);

            hodSum += y;
            hodErr2Sum += yErr * yErr;

            if (yErr > 0.0) {
                double w = 1.0 / (yErr * yErr);
                hodWeightedSum += w * y;
                hodWeightSum += w;
            }

            hodPoint++;
        }
        else {
            cout << "Run " << rpt.runNumber << " missing HMS hodoscope keys." << endl;
        }
    }

    double hodMeanAvg = hodSum / hodPoint;
    double hodMeanAvgErr = sqrt(hodErr2Sum) / hodPoint;

    double hodWtAvg = 0.0;
    double hodWtAvgErr = 0.0;

    if (hodWeightSum > 0.0) {
        hodWtAvg = hodWeightedSum / hodWeightSum;
        hodWtAvgErr = sqrt(1.0 / hodWeightSum);
    }

    g_eff_hms_hod->GetYaxis()->SetRangeUser(0.990, 1.00);
    g_eff_hms_hod->Draw("AP");

    cout << "WtAvg_HMS_Hod_Eff = " << hodWtAvg << " +/- " << hodWtAvgErr << endl;
    cout << "MeanAvg_HMS_Hod_Eff = " << hodMeanAvg << " +/- " << hodMeanAvgErr << endl;

    c_eff_hms_hod->Update();



    // SHMS detector efficiencies

    // Aerogel efficiency

    // RF efficiency

    // Hodoscope efficiency

    // PDF output
    TString pdfName = Form("%s/Efficiencies.pdf", pathOut.Data());
    c_eff_hms->Print(Form("%s[", pdfName.Data()), "pdf");
    c_eff_hms->Print(pdfName.Data(), "pdf");
    c_eff_shms->Print(pdfName.Data(), "pdf");
    c_eff_hms_cer->Print(pdfName.Data(), "pdf");
    c_eff_hms_cal->Print(pdfName.Data(), "pdf");
    c_eff_hms_hod->Print(pdfName.Data(), "pdf");
    c_eff_hms_hod->Print(Form("%s]", pdfName.Data()), "pdf");
}

