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

void Detectors()
{
    // Open the file containing the tree.
    TFile *fin = NULL;
    TString pathIn = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/ROOTfiles/Analysis/PionLT";
    TString pathOut = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/HISTOGRAMS";
    gStyle->SetOptStat(1110); 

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
    // allCuts += " && " + aero;
    // allCuts += " && " + hgc;
    // allCuts += " && " + ngc;
    allCuts += " && " + hcal;
    allCuts += " && " + hcer;
    // allCuts += " && " + rf;
    // allCuts += " && " + pcal;
    // allCuts += " && " + ct;



    // Plotting
    // ----------------------------------------

    // Plotting cut variables vs missing mass to check values

    // HMS variables vs missing mass

    // ===== H.cal.etottracknorm (cut at 0.75) =====

    // 2D: H.cal.etottracknorm vs MMpi
    auto h2_hcal_vs_mm = new TH2F("h2_hcal_vs_mm",
                                "H.cal.etottracknorm vs MM_{#pi}; P.kin.secondary.MMpi; H.cal.etottracknorm",
                                300, 0.01, 2.0,
                                300, 0.01, 2.0);
    ch->Project("h2_hcal_vs_mm", "H.cal.etottracknorm : P.kin.secondary.MMpi", allCuts.Data());

    auto c_hcal_vs_mm = new TCanvas("c_hcal_vs_mm", "hcal vs mm", 700, 500);
    c_hcal_vs_mm->cd();
    c_hcal_vs_mm->SetLogz();
    h2_hcal_vs_mm->Draw("COLZ");
    {
    double xmin = h2_hcal_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_hcal_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 0.6, xmax, 0.6);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(2);
    L->Draw("SAME");
    }

    // 1D: overlay no cut vs with hcal cut
    //auto h_hcal_noCut  = new TH1F("h_hcal_noCut",  "H.cal.etottracknorm; H.cal.etottracknorm; Counts", 300, 0.01, 2.0);
    auto h_hcal_withCut= new TH1F("h_hcal_withCut","H.cal.etottracknorm; H.cal.etottracknorm; Counts", 300, 0.01, 2.0);
    //ch->Project("h_hcal_noCut",   "H.cal.etottracknorm");
    ch->Project("h_hcal_withCut", "H.cal.etottracknorm", allCuts.Data());

    auto c_hcal_1D = new TCanvas("c_hcal_1D", "hcal 1D", 700, 500);
    c_hcal_1D->cd();
    //h_hcal_noCut->SetLineColor(kBlue+1);
    //h_hcal_noCut->Draw("HIST");
    h_hcal_withCut->SetLineColor(kBlue+1);
    h_hcal_withCut->SetLineWidth(1);
    h_hcal_withCut->Draw("HIST");
    {
    double ymax = h_hcal_withCut->GetMaximum();
    TLine *L1 = new TLine(0.6, 0.0, 0.6, ymax);
    L1->SetLineColor(kRed);
    L1->SetLineStyle(2);
    L1->SetLineWidth(2);
    L1->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_hcal_withCut, "With cuts (Accept + CT)", "l");
    leg->Draw();
    }


    // ===== H.cer.npeSum (cut at 2.5) =====

    // 2D: H.cer.npeSum vs MMpi
    auto h2_hcer_vs_mm = new TH2F("h2_hcer_vs_mm",
                                "H.cer.npeSum vs MM_{#pi}; P.kin.secondary.MMpi; H.cer.npeSum",
                                300, 0.01, 2.0,
                                300, 0.01, 10.0);
    ch->Project("h2_hcer_vs_mm", "H.cer.npeSum : P.kin.secondary.MMpi", allCuts.Data());

    auto c_hcer_vs_mm = new TCanvas("c_hcer_vs_mm", "hcer vs mm", 700, 500);
    c_hcer_vs_mm->cd();
    c_hcer_vs_mm->SetLogz();
    h2_hcer_vs_mm->Draw("COLZ");
    {
    double xmin = h2_hcer_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_hcer_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 2.0, xmax, 2.0);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(2);
    L->Draw("SAME");
    }

    // 1D: overlay no cut vs with hcer cut
    auto h_hcer_withCut= new TH1F("h_hcer_withCut","H.cer.npeSum; H.cer.npeSum; Counts", 300, 0.01, 20.0);
    ch->Project("h_hcer_withCut", "H.cer.npeSum", allCuts.Data());

    auto c_hcer_1D = new TCanvas("c_hcer_1D", "hcer 1D", 700, 500);
    c_hcer_1D->cd();
    h_hcer_withCut->SetLineColor(kBlue+1);
    h_hcer_withCut->SetLineWidth(1);
    h_hcer_withCut->Draw("HIST");
    {
    double ymax = h_hcer_withCut->GetMaximum();
    TLine *L2 = new TLine(2.0, 0.0, 2.0, ymax);
    L2->SetLineColor(kRed);
    L2->SetLineStyle(2);
    L2->SetLineWidth(2);
    L2->Draw("SAME");
    }
    {
    auto leg = new TLegend(0.60, 0.72, 0.88, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_hcer_withCut, "With cuts (CT, RF, HCal)", "l");
    leg->Draw();
    }


    // ===== P.hgcer.npeSum =====

    // 2D: P.hgcer.npeSum vs MMpi
    auto h2_phgc_vs_mm = new TH2F("h2_phgc_vs_mm",
                                "P.hgcer.npeSum vs MM_{#pi}; P.kin.secondary.MMpi; P.hgcer.npeSum",
                                300, 0.01, 2.0,
                                35, -1.0, 6.0);
    ch->Project("h2_phgc_vs_mm", "P.hgcer.npeSum : P.kin.secondary.MMpi", allCuts.Data());

    auto c_phgc_vs_mm = new TCanvas("c_phgc_vs_mm", "phgc vs mm", 700, 500);
    c_phgc_vs_mm->cd();
    c_phgc_vs_mm->SetLogz();
    h2_phgc_vs_mm->Draw("COLZ");
    {
    double xmin = h2_phgc_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_phgc_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 0.2, xmax, 0.2);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(3);
    L->Draw("SAME");
    }

    // 1D: overlay no cut vs with hcer cut
    auto h_phgc_withCut= new TH1F("h_phgc_withCut","P.hgcer.npeSum; P.hgcer.npeSum; Counts", 30, -1.0, 2.0);
    ch->Project("h_phgc_withCut", "P.hgcer.npeSum", allCuts.Data());

    auto c_phgc_1D = new TCanvas("c_phgc_1D", "phgc 1D", 700, 500);
    c_phgc_1D->cd();
    c_phgc_1D->SetLogy();
    h_phgc_withCut->SetLineColor(kBlue+1);
    h_phgc_withCut->SetLineWidth(1);
    h_phgc_withCut->Draw("HIST");
    //h_phgc_withCut->GetXaxis()->SetRangeUser(-2.0, 6.0);
    {
    double ymax = h_phgc_withCut->GetMaximum();
    TLine *L2 = new TLine(0.2, 0.0, 0.2, ymax);
    L2->SetLineColor(kRed);
    L2->SetLineStyle(2);
    L2->SetLineWidth(3);
    L2->Draw("SAME");
    }
    {
    auto leg = new TLegend(0.45, 0.72, 0.68, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_phgc_withCut, "With cuts (CT, RF, HCal, HCer)", "l");
    leg->Draw();
    }

    // ===== P.ngcer.npeSum =====

    // 2D: P.ngcer.npeSum vs MMpi
    auto h2_pngc_vs_mm = new TH2F("h2_pngc_vs_mm",
                                "P.ngcer.npeSum vs MM_{#pi}; P.kin.secondary.MMpi; P.ngcer.npeSum",
                                300, 0.01, 2.0,
                                50, -1.0, 19.0);
    ch->Project("h2_pngc_vs_mm", "P.ngcer.npeSum : P.kin.secondary.MMpi", allCuts.Data());

    auto c_pngc_vs_mm = new TCanvas("c_pngc_vs_mm", "pngc vs mm", 700, 500);
    c_pngc_vs_mm->cd();
    c_pngc_vs_mm->SetLogz();
    h2_pngc_vs_mm->Draw("COLZ");
    {
    double xmin = h2_pngc_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_pngc_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 10.0, xmax, 10.0);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(3);
    L->Draw("SAME");
    }

    // 1D: overlay no cut vs with hcer cut
    auto h_pngc_withCut= new TH1F("h_pngc_withCut","P.ngcer.npeSum; P.ngcer.npeSum; Counts", 200, -1.0, 19.0);
    ch->Project("h_pngc_withCut", "P.ngcer.npeSum", allCuts.Data());

    auto c_pngc_1D = new TCanvas("c_pngc_1D", "pngc 1D", 700, 500);
    c_pngc_1D->cd();
    c_pngc_1D->SetLogy();
    h_pngc_withCut->SetLineColor(kBlue+1);
    h_pngc_withCut->SetLineWidth(1);
    h_pngc_withCut->Draw("HIST");
    //h_phgc_withCut->GetXaxis()->SetRangeUser(-2.0, 6.0);
    {
    double ymax = h_pngc_withCut->GetMaximum();
    TLine *L2 = new TLine(10.0, 0.0, 10.0, ymax);
    L2->SetLineColor(kRed);
    L2->SetLineStyle(2);
    L2->SetLineWidth(3);

    // Histograms
    auto h_mm_none  = new TH1F("h_mm_none",  "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);
    auto h_mm_accept   = new TH1F("h_mm_accept",   "P.kin.secondary.MMpi;P.kin.secondary.MMpi;Counts", 300, 0.10, 2.10);

    L2->Draw("SAME");
    }
    {
    auto leg = new TLegend(0.45, 0.72, 0.68, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_pngc_withCut, "With cuts (CT, RF, HCal, HCer)", "l");
    leg->Draw();
    }



    // ===== P.aero.npeSum =====

    // 2D: P.aero.npeSum vs MMpi
    auto h2_aero_vs_mm = new TH2F("h2_aero_vs_mm",
            "P.aero.npeSum vs MM_{#pi}; P.kin.secondary.MMpi; P.aero.npeSum",
            300, 0.01, 2.0,
            35, -1.0, 6.0);
    ch->Project("h2_aero_vs_mm", "P.aero.npeSum : P.kin.secondary.MMpi", allCuts.Data());

    auto c_aero_vs_mm = new TCanvas("c_aero_vs_mm", "aero vs mm", 700, 500);
    c_aero_vs_mm->cd();
    c_aero_vs_mm->SetLogz();
    h2_aero_vs_mm->Draw("COLZ");
    {
    double xmin = h2_aero_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_aero_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 0.2, xmax, 0.2);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(3);
    L->Draw("SAME");
    }

    // 1D: overlay with cuts
    auto h_aero_withCut= new TH1F("h_aero_withCut","P.aero.npeSum; P.aero.npeSum; Counts", 30, -1.0, 2.0);
    ch->Project("h_aero_withCut", "P.aero.npeSum", allCuts.Data());

    auto c_aero_1D = new TCanvas("c_aero_1D", "aero 1D", 700, 500);
    c_aero_1D->cd();
    c_aero_1D->SetLogy();
    h_aero_withCut->SetLineColor(kBlue+1);
    h_aero_withCut->SetLineWidth(1);
    h_aero_withCut->Draw("HIST");
    //h_phgc_withCut->GetXaxis()->SetRangeUser(-2.0, 6.0);
    {
    double ymax = h_aero_withCut->GetMaximum();
    TLine *L2 = new TLine(0.2, 0.0, 0.2, ymax);
    L2->SetLineColor(kRed);
    L2->SetLineStyle(2);
    L2->SetLineWidth(3);
    L2->Draw("SAME");
    }
    {
    auto leg = new TLegend(0.45, 0.72, 0.68, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_aero_withCut, "With cuts (Accept, CT, HCal, HCer)", "l");
    leg->Draw();
    }    

    // ===== P.cal.etottracknorm =====

    // 2D: P.cal.etottracknorm vs MMpi
    auto h2_pcal_vs_mm = new TH2F("h2_pcal_vs_mm",
            "P.cal.etottracknorm vs MM_{#pi}; P.kin.secondary.MMpi; P.cal.etottracknorm",
            300, 0.01, 2.0,
            70, -1.0, 6.0);
    ch->Project("h2_pcal_vs_mm", "P.cal.etottracknorm : P.kin.secondary.MMpi", allCuts.Data());

    auto c_pcal_vs_mm = new TCanvas("c_pcal_vs_mm", "pcal vs mm", 700, 500);
    c_pcal_vs_mm->cd();
    c_pcal_vs_mm->SetLogz();
    h2_pcal_vs_mm->Draw("COLZ");
    {
    double xmin = h2_pcal_vs_mm->GetXaxis()->GetXmin();
    double xmax = h2_pcal_vs_mm->GetXaxis()->GetXmax();
    TLine *L = new TLine(xmin, 0.2, xmax, 0.2);
    L->SetLineColor(kRed);
    L->SetLineStyle(2);
    L->SetLineWidth(3);
    // L->Draw("SAME");
    }

    // 1D: overlay with cuts
    auto h_pcal_withCut= new TH1F("h_pcal_withCut","P.cal.etottracknorm; P.cal.etottracknorm; Counts", 60, -1.0, 2.0);
    ch->Project("h_pcal_withCut", "P.cal.etottracknorm", allCuts.Data());

    auto c_pcal_1D = new TCanvas("c_pcal_1D", "pcal 1D", 700, 500);
    c_pcal_1D->cd();
    c_pcal_1D->SetLogy();
    h_pcal_withCut->SetLineColor(kBlue+1);
    h_pcal_withCut->SetLineWidth(1);
    h_pcal_withCut->Draw("HIST");
    //h_phgc_withCut->GetXaxis()->SetRangeUser(-2.0, 6.0);
    {
    double ymax = h_pcal_withCut->GetMaximum();
    TLine *L2 = new TLine(0.2, 0.0, 0.2, ymax);
    L2->SetLineColor(kRed);
    L2->SetLineStyle(2);
    L2->SetLineWidth(3);
    // L2->Draw("SAME");
    }
    {
    auto leg = new TLegend(0.45, 0.72, 0.68, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_pcal_withCut, "With cuts (CT, RF, HCal, HCer)", "l");
    leg->Draw();
    }



    // HMS heavy gas Cherenkov 3D plot

    TProfile2D* h2HMS_HGC = new TProfile2D(
        "h2HMS_HGC",
        "HMS HGC Mean NPE in X-Y Plane;X Position (cm);Y Position (cm); ",
        100, -50, 50,
        100, -50, 50
    );

    ch->Project(
        "h2HMS_HGC",
        "H.cer.npeSum:H.cer.yAtCer:H.cer.xAtCer"//,allCuts.Data()
    );

    TCanvas* c_hgc = new TCanvas("c_hgc", "HMS HGC Map", 800, 600);
    c_hgc->cd();
    h2HMS_HGC->Draw("COLZ");
    gPad->Update();



    // HMS detectors plotted against each other

    auto h2_hcal_hcer = new TH2F("h2_hcal_hcer",
        "e^{-} in HMS;Calorimeter Edep/P;Gas Cherenkov Photoelectrons",
        100, 0.0, 1.3,
        100, 0.0, 20.0);

    // Add a basic cut to remove garbage events (no calorimeter/cherenkov signal)
    TCut hms_cut = "H.cal.etottracknorm > 0.01";

    ch->Project("h2_hcal_hcer", "H.cer.npeSum:H.cal.etottracknorm", hms_cut);

    auto c_hcal_hcer = new TCanvas("c_hcal_hcer", "hcal vs hcer", 700, 500);
    c_hcal_hcer->cd();
    gPad->SetLogz();
    //gStyle->SetPalette(kBird);
    gStyle->SetOptStat(0);
    h2_hcal_hcer->Draw("COLZ");


    // SHMS detectors plotted against each other

    auto h2_paero_phgc = new TH2F("h2_paero_phgc",
        "#pi^{+} in SHMS;Aerogel Cherenkov Photoelectrons;Heavy Gas Cherenkov Photoelectrons",
        100, 0.01, 40.0,
        100, 0.0, 40.0);

    ch->Project("h2_paero_phgc", "P.hgcer.npeSum:P.aero.npeSum");

    auto c_paero_phgc = new TCanvas("c_paero_phgc", "paero vs phgc", 700, 500);
    c_paero_phgc->cd();
    gPad->SetLogz();
    //gStyle->SetPalette(kBird); 
    gStyle->SetOptStat(0);
    h2_paero_phgc->Draw("COLZ");


    // ----------------------------------------
    // Saving outputs
    // ----------------------------------------

    // Write histograms to ROOT file
    h2_hcal_vs_mm->Write();
    h_hcal_withCut->Write();
    h2_hcer_vs_mm->Write();
    h_hcer_withCut->Write();
    h2_phgc_vs_mm->Write();
    h_phgc_withCut->Write();
    h2_pngc_vs_mm->Write();
    h_pngc_withCut->Write();
    h2_aero_vs_mm->Write();
    h_aero_withCut->Write();
    h2_pcal_vs_mm->Write();
    h_pcal_withCut->Write();
    h2HMS_HGC->Write();
    

    // Print all plots to a single PDF
    TString pdfName = Form("%s/Detectors.pdf", pathOut.Data());
    c_hcal_vs_mm->Print(Form("%s[", pdfName.Data()), "pdf");
    c_hcal_vs_mm->Print(pdfName.Data(), "pdf");
    c_hcal_1D->Print(pdfName.Data(), "pdf");
    c_hcer_vs_mm->Print(pdfName.Data(), "pdf");
    c_hcer_1D->Print(pdfName.Data(), "pdf");
    c_phgc_vs_mm->Print(pdfName.Data(), "pdf");
    c_phgc_1D->Print(pdfName.Data(), "pdf");
    c_pngc_vs_mm->Print(pdfName.Data(), "pdf");
    c_pngc_1D->Print(pdfName.Data(), "pdf");
    c_aero_vs_mm->Print(pdfName.Data(), "pdf");
    c_aero_1D->Print(pdfName.Data(), "pdf");
    c_pcal_vs_mm->Print(pdfName.Data(), "pdf");
    c_pcal_1D->Print(pdfName.Data(), "pdf");
    c_hgc->Print(pdfName.Data(), "pdf");
    c_hcal_hcer->Print(pdfName.Data(), "pdf");
    c_paero_phgc->Print(pdfName.Data(), "pdf");
    c_paero_phgc->Print(Form("%s]", pdfName.Data()), "pdf");  // close PDF

    // ----------------------------------------

    fout->Write();
    fout->Close();

}