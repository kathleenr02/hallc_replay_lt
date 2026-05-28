#include "TFile.h"
#include "TH1F.h"
#include "TF1.h"
#include "TGraph.h"
#include "TGraphErrors.h"
#include "TLatex.h"
#include "TText.h"
#include "TH2D.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TEllipse.h"
#include "TMath.h"
#include "TTree.h"
#include "TChain.h"
#include "TLorentzVector.h"
#include <iostream>
#include <fstream>
#include "TFormula.h"
#include "TLatex.h"
#include "TSystem.h"
#include "TString.h"
#include <algorithm>
#include <vector>

using namespace std;

void MissingMass()
{
    // Open the file containing the tree.
    TFile *fin = NULL;
    TString pathIn = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/ROOTfiles/Analysis/PionLT";
    TString pathOut = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/HISTOGRAMS";
    gStyle->SetOptStat(1); 

    // Run lists for LD+ 1.6Q 3.8W 0.03t
    int runList[] = {16421, 16422, 16423, 16424, 16425, 16426, 16427, 16428, 16429, 16430, 16433, 16434, 16435, 16439, 16440, 16441, 16442, 16443, 16444}; // 32 uA
    //int runList[] = {16445, 16446, 16447, 16448, 16449, 16450, 16451, 16452, 16453, 16454, 16455, 16456, 16457, 16461, 16462, 16463, 16464, 16465, 16466, 16467, 16468, 16469, 16470, 16471, 16473, 16474, 16475, 16476, 16477, 16478, 16480}; // 75 uA

    // Charge accumulated - to combine beam currents, weight by charge?
    // Just add for now and will look at later
    double Q_32uA = 887.679; // mC
    double Q_75uA = 1789.113; // mC

    TChain *ch = new TChain("T");
    for (size_t i = 0; i < sizeof(runList)/sizeof(int); i++)
    {
        ch->AddFile(Form("%s/PionLT_ProdCoin_replay_production_%i_-1.root", pathIn.Data(), runList[i]));
    }

    if(ch == nullptr)
        cout<<"something went wrong! abort!"<<endl;


        
    // Save histograms to output ROOT file
    // ----------------------------------------
    TFile *fout = new TFile(Form("%s/Detectors.root",pathOut.Data()), "RECREATE");

    gStyle->SetPalette(kRainBow);
    gStyle->SetCanvasPreferGL(kTRUE);
    gStyle->SetOptFit(1);
    gStyle->SetTitleSize(.05, "xyz");
    gStyle->SetTitleOffset(1.4, "xy");
    gStyle->SetLabelSize(.05, "xyz");
    gStyle->SetPadTopMargin(0.12);
    gStyle->SetPadBottomMargin(0.15);
    gStyle->SetPadRightMargin(0.17);
    gStyle->SetPadLeftMargin(0.17);
    // ----------------------------------------


    // Pi+ Cuts // hgc cut left till end 
    // ----------------------------------------
    // Acceptance
    TString phodo = "P.hod.goodstarttime == 1";
    TString pdp = "P.gtr.dp > -10 && P.gtr.dp < 20";
    TString pth = "abs(P.gtr.th) < 0.06";
    TString pph = "abs(P.gtr.ph) < 0.04";

    TString hhodo = "H.hod.goodstarttime == 1";
    TString hdp = "abs(H.gtr.dp) < 8";
    TString hth = "abs(H.gtr.th) < 0.08";
    TString hph = "abs(H.gtr.ph) < 0.045";

    // Timing
    TString rf = "RFTime.SHMS_RFtimeDist > 1.4 && RFTime.SHMS_RFtimeDist < 3.2";
    TString ct = "abs(CTime.ePiCoinTime_ROC1-0.881) < 2.0";

    // PID
    TString aero = "P.aero.npeSum > 0.2";
    TString hgc  = "P.hgcer.npeSum > 0.2";
    TString hcal = "H.cal.etottracknorm > 0.6";
    TString hcer = "H.cer.npeSum > 2.0";
    // ----------------------------------------

    TString accept = "1";

    accept += " && " + phodo;
    accept += " && " + hhodo;
    accept += " && " + pdp;
    accept += " && " + pth;
    accept += " && " + pph;
    accept += " && " + hdp;
    accept += " && " + hth;
    accept += " && " + hph;

    TString allCuts = "1";

    allCuts += " && " + accept;
    allCuts += " && " + ct;
    allCuts += " && " + rf;
    allCuts += " && " + hcal;
    allCuts += " && " + hcer;
    allCuts += " && " + aero;

    // allCuts += " && " + aero;
    // allCuts += " && " + hgc;
    // allCuts += " && " + ngc;
    // allCuts += " && " + pcal;

    // Plotting missing mass after every cut to check effectiveness

    // Build cumulative cut strings
    TString cut_none   = "1";
    TString cut_accept    = cut_none    + " && " + accept;
    TString cut_ct    = cut_accept  + " && " + ct;


    // Histograms
    auto h_mm_none  = new TH1F("h_mm_none",  "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_accept   = new TH1F("h_mm_accept",   "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_ct  = new TH1F("h_mm_ct",    "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);

    ch->Project("h_mm_none", "P.kin.secondary.MMpi", cut_none.Data());
    ch->Project("h_mm_accept",  "P.kin.secondary.MMpi", cut_accept.Data());
    ch->Project("h_mm_ct",   "P.kin.secondary.MMpi", cut_ct.Data());

    // Style 
    h_mm_none->SetLineColor(kOrange);
    h_mm_none->SetLineWidth(2);

    h_mm_accept->SetLineColor(kRed);
    h_mm_accept->SetLineWidth(2);

    h_mm_ct->SetLineColor(kGreen+2);
    h_mm_ct->SetLineWidth(2);


    auto c_mm_afterCuts = new TCanvas("c_mm_afterCuts", "Missing mass after each cut", 900, 700);
    c_mm_afterCuts->cd();

    h_mm_none->SetTitle("Missing Mass after each cut");
    h_mm_none->GetXaxis()->SetTitle("P.kin.secondary.MMpi");
    h_mm_none->GetYaxis()->SetTitle("Counts");
    h_mm_none->SetMaximum(1.10 * h_mm_none->GetMaximum());

    h_mm_none->Draw("HIST");
    h_mm_accept->Draw("HIST SAME");
    h_mm_ct->Draw("HIST SAME");

    auto leg_mm = new TLegend(0.2, 0.60, 0.45, 0.86);
    leg_mm->SetBorderSize(0);
    leg_mm->SetFillStyle(0);
    leg_mm->SetTextSize(0.03);
    leg_mm->AddEntry(h_mm_none, "Without Cuts", "l");
    leg_mm->AddEntry(h_mm_accept,   "With Accept cut", "l");
    leg_mm->AddEntry(h_mm_ct,   "With CT cut", "l");
    leg_mm->Draw();


    // Plotting missing mass after every cut to check effectiveness

    // Build cumulative cut strings
    TString cut_hcer = cut_ct + " && " + hcer;
    TString cut_hcal = cut_hcer + " && " + hcal;
    TString cut_aero = cut_hcal + " && " + aero; 
    TString cut_all = cut_aero + " && " + rf;


    // Histograms
    auto h_mm_hcer  = new TH1F("h_mm_hcer",    "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_hcal = new TH1F("h_mm_hcal", "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_aero = new TH1F("h_mm_aero", "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_all = new TH1F("h_mm_all", "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);

    ch->Project("h_mm_ct",   "P.kin.secondary.MMpi", cut_ct.Data());
    ch->Project("h_mm_hcer", "P.kin.secondary.MMpi", cut_hcer.Data());
    ch->Project("h_mm_hcal",   "P.kin.secondary.MMpi", cut_hcal.Data());
    ch->Project("h_mm_aero", "P.kin.secondary.MMpi", cut_aero.Data());
    ch->Project("h_mm_all", "P.kin.secondary.MMpi", cut_all.Data());

    // Style

    h_mm_ct->SetLineColor(kOrange);
    h_mm_ct->SetLineWidth(2);

    h_mm_hcer->SetLineColor(kGreen+2);
    h_mm_hcer->SetLineWidth(2);

    h_mm_hcal->SetLineColor(kCyan+1);
    h_mm_hcal->SetLineWidth(2);

    h_mm_aero->SetLineColor(kBlue+1);
    h_mm_aero->SetLineWidth(2);

    h_mm_all->SetLineColor(kMagenta+1);
    h_mm_all->SetLineWidth(2);

    auto c_mm_aftertiming = new TCanvas("c_mm_aftertiming", "Missing mass after cuts", 900, 700);
    c_mm_aftertiming->cd();
    // gPad->SetLogy();

    h_mm_ct->SetTitle("Missing Mass after each cut");
    h_mm_ct->GetXaxis()->SetTitle("P.kin.secondary.MMpi");
    h_mm_ct->GetYaxis()->SetTitle("Counts");
    h_mm_ct->SetMaximum(1.10 * h_mm_ct->GetMaximum());

    h_mm_ct->Draw("HIST");
    h_mm_hcer->Draw("HIST SAME");
    h_mm_hcal->Draw("HIST SAME");
    h_mm_aero->Draw("HIST SAME");
    h_mm_all->Draw("HIST SAME");

    auto leg_mm1 = new TLegend(0.2, 0.60, 0.45, 0.86);
    leg_mm1->SetBorderSize(0);
    leg_mm1->SetFillStyle(0);
    leg_mm1->SetTextSize(0.03);
    leg_mm1->AddEntry(h_mm_ct, "With Accept + CT", "l");
    leg_mm1->AddEntry(h_mm_hcer, "With Hcer cut", "l");
    leg_mm1->AddEntry(h_mm_hcal,   "With Hcal cut", "l");
    leg_mm1->AddEntry(h_mm_aero,   "With Aero cut", "l");
    leg_mm1->AddEntry(h_mm_all,   "With RF cut", "l");
    leg_mm1->Draw();


    // ----------------------------------------
    // Saving outputs
    // ----------------------------------------

    // Write histograms to ROOT file

    h_mm_none->Write();
    h_mm_accept->Write();
    h_mm_ct->Write();
    h_mm_hcer->Write();
    h_mm_hcal->Write();
    h_mm_aero->Write();
    h_mm_all->Write();

    // Print all plots to a single PDF
    TString pdfName = Form("%s/MissingMass.pdf", pathOut.Data());
    c_mm_afterCuts->Print(Form("%s[", pdfName.Data()), "pdf");
    c_mm_afterCuts->Print(pdfName.Data(), "pdf");
    c_mm_aftertiming->Print(pdfName.Data(), "pdf");
    c_mm_aftertiming->Print(Form("%s]", pdfName.Data()), "pdf");

    // ----------------------------------------

    fout->Write();
    fout->Close();

}