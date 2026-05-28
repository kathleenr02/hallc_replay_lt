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

void Acceptance()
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
    TFile *fout = new TFile(Form("%s/Acceptance.root",pathOut.Data()), "RECREATE");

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

    TString allCuts = "1";

    allCuts += " && " + phodo;
    allCuts += " && " + hhodo;
    allCuts += " && " + pdp;
    allCuts += " && " + pth;
    allCuts += " && " + pph;
    allCuts += " && " + hdp;
    allCuts += " && " + hth;
    allCuts += " && " + hph;
    // allCuts += " && " + aero;
    // allCuts += " && " + hgc;
    // allCuts += " && " + ngc;
    // allCuts += " && " + hcal;
    // allCuts += " && " + hcer;
    // allCuts += " && " + rf;
    // allCuts += " && " + pcal;
    // allCuts += " && " + ct;


    // Plotting
    // ---------------------------------------

    // HMS Event Selection

    // H.gtr.dp

    auto h_hdp_noCut= new TH1F("h_hdp_noCut","H.gtr.dp; H.gtr.dp; Counts", 300, -15.0, 15.0);
    auto h_hdp_withCut= new TH1F("h_hdp_withCut","H.gtr.dp; H.gtr.dp; Counts", 300, -15.0, 15.0);
    ch->Project("h_hdp_noCut",   "H.gtr.dp");
    ch->Project("h_hdp_withCut", "H.gtr.dp", allCuts.Data());

    auto c_hdp_1D = new TCanvas("c_hdp_1D", "hdp 1D", 700, 500);
    c_hdp_1D->cd();
    gPad->SetLogy();
    h_hdp_noCut->SetLineColor(kBlue+1);
    h_hdp_noCut->SetLineWidth(1);
    h_hdp_noCut->Draw("HIST");
    h_hdp_withCut->SetLineColor(kRed);
    h_hdp_withCut->SetLineWidth(1);
    h_hdp_withCut->Draw("SAME");
    {
    double ymax_ = h_hdp_noCut->GetMaximum();
    TLine *l1 = new TLine(-8.0, 0, -8.0, ymax_);
    TLine *l2 = new TLine(8.0, 0, 8.0, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_hdp_noCut, "No cuts", "l");
    leg->AddEntry(h_hdp_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }

    // ----------------------------------------
    // H.gtr.th

    auto h_hth_noCut= new TH1F("h_hth_noCut","H.gtr.th; H.gtr.th; Counts", 300, -0.4, 0.4);
    auto h_hth_withCut= new TH1F("h_hth_withCut","H.gtr.th; H.gtr.th; Counts", 300, -0.4, 0.4);
    ch->Project("h_hth_noCut",   "H.gtr.th");
    ch->Project("h_hth_withCut", "H.gtr.th", allCuts.Data());

    auto c_hth_1D = new TCanvas("c_hth_1D", "hth 1D", 700, 500);
    c_hth_1D->cd();
    h_hth_noCut->SetLineColor(kBlue+1);
    h_hth_noCut->SetLineWidth(1);
    h_hth_noCut->Draw("HIST");
    h_hth_withCut->SetLineColor(kRed);
    h_hth_withCut->SetLineWidth(1);
    h_hth_withCut->Draw("SAME");
    {
    double ymax_ = h_hth_noCut->GetMaximum();
    TLine *l1 = new TLine(-0.08, 0, -0.08, ymax_);
    TLine *l2 = new TLine(0.08, 0, 0.08, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_hth_noCut, "No cuts", "l");
    leg->AddEntry(h_hth_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }

    // ----------------------------------------    
    // H.gtr.ph

    auto h_hph_noCut= new TH1F("h_hph_noCut","H.gtr.ph; H.gtr.ph; Counts", 300, -0.2, 0.2);
    auto h_hph_withCut= new TH1F("h_hph_withCut","H.gtr.ph; H.gtr.ph; Counts", 300, -0.2, 0.2);
    ch->Project("h_hph_noCut",   "H.gtr.ph");
    ch->Project("h_hph_withCut", "H.gtr.ph", allCuts.Data());

    auto c_hph_1D = new TCanvas("c_hph_1D", "hph 1D", 700, 500);
    c_hph_1D->cd();
    h_hph_noCut->SetLineColor(kBlue+1);
    h_hph_noCut->SetLineWidth(1);
    h_hph_noCut->Draw("HIST");
    h_hph_withCut->SetLineColor(kRed);
    h_hph_withCut->SetLineWidth(1);
    h_hph_withCut->Draw("SAME");
    {
    double ymax_ = h_hph_noCut->GetMaximum();
    TLine *l1 = new TLine(-0.045, 0, -0.045, ymax_);
    TLine *l2 = new TLine(0.045, 0, 0.045, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_hph_noCut, "No cuts", "l");
    leg->AddEntry(h_hph_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }  

    // ----------------------------------------    
    // SHMS Event Selection

    // P.gtr.dp

    auto h_pdp_noCut= new TH1F("h_pdp_noCut","P.gtr.dp; P.gtr.dp; Counts", 300, -30.0, 30.0);
    auto h_pdp_withCut= new TH1F("h_pdp_withCut","P.gtr.dp; P.gtr.dp; Counts", 300, -30.0, 30.0);
    ch->Project("h_pdp_noCut",   "P.gtr.dp");
    ch->Project("h_pdp_withCut", "P.gtr.dp", allCuts.Data());

    auto c_pdp_1D = new TCanvas("c_pdp_1D", "pdp 1D", 700, 500);
    c_pdp_1D->cd();
    gPad->SetLogy();
    h_pdp_noCut->SetLineColor(kBlue+1);
    h_pdp_noCut->SetLineWidth(1);
    h_pdp_noCut->Draw("HIST");
    h_pdp_withCut->SetLineColor(kRed);
    h_pdp_withCut->SetLineWidth(1);
    h_pdp_withCut->Draw("SAME");
    {
    double ymax_ = h_pdp_noCut->GetMaximum();
    TLine *l1 = new TLine(-10.0, 0, -10.0, ymax_);
    TLine *l2 = new TLine(20.0, 0, 20.0, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_pdp_noCut, "No cuts", "l");
    leg->AddEntry(h_pdp_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }

    // ----------------------------------------
    // P.gtr.th

    auto h_pth_noCut= new TH1F("h_pth_noCut","P.gtr.th; P.gtr.th; Counts", 300, -0.4, 0.4);
    auto h_pth_withCut= new TH1F("h_pth_withCut","P.gtr.th; P.gtr.th; Counts", 300, -0.4, 0.4);
    ch->Project("h_pth_noCut",   "P.gtr.th");
    ch->Project("h_pth_withCut", "P.gtr.th", allCuts.Data());

    auto c_pth_1D = new TCanvas("c_pth_1D", "pth 1D", 700, 500);
    c_pth_1D->cd();
    h_pth_noCut->SetLineColor(kBlue+1);
    h_pth_noCut->SetLineWidth(1);
    h_pth_noCut->Draw("HIST");
    h_pth_withCut->SetLineColor(kRed);
    h_pth_withCut->SetLineWidth(1);
    h_pth_withCut->Draw("SAME");
    {
    double ymax_ = h_pth_noCut->GetMaximum();
    TLine *l1 = new TLine(-0.06, 0, -0.06, ymax_);
    TLine *l2 = new TLine(0.06, 0, 0.06, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_pth_noCut, "No cuts", "l");
    leg->AddEntry(h_pth_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }

    // ----------------------------------------    
    // P.gtr.ph

    auto h_pph_noCut= new TH1F("h_pph_noCut","P.gtr.ph; P.gtr.ph; Counts", 300, -0.2, 0.2);
    auto h_pph_withCut= new TH1F("h_pph_withCut","P.gtr.ph; P.gtr.ph; Counts", 300, -0.2, 0.2);
    ch->Project("h_pph_noCut",   "P.gtr.ph");
    ch->Project("h_pph_withCut", "P.gtr.ph", allCuts.Data());

    auto c_pph_1D = new TCanvas("c_pph_1D", "pph 1D", 700, 500);
    c_pph_1D->cd();
    h_pph_noCut->SetLineColor(kBlue+1);
    h_pph_noCut->SetLineWidth(1);
    h_pph_noCut->Draw("HIST");
    h_pph_withCut->SetLineColor(kRed);
    h_pph_withCut->SetLineWidth(1);
    h_pph_withCut->Draw("SAME");
    {
    double ymax_ = h_pph_noCut->GetMaximum();
    TLine *l1 = new TLine(-0.04, 0, -0.04, ymax_);
    TLine *l2 = new TLine(0.04, 0, 0.04, ymax_);
    l1->SetLineColor(kBlack); l2->SetLineColor(kBlack);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(2);    l2->SetLineWidth(2);
    l1->Draw("SAME");
    l2->Draw("SAME");
    }

    {
    auto leg = new TLegend(0.20, 0.70, 0.45, 0.85);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_pph_noCut, "No cuts", "l");
    leg->AddEntry(h_pph_withCut, "With cuts (Accept)", "l");
    leg->Draw();
    }    


    // ----------------------------------------
    // Saving outputs
    // ----------------------------------------

    // Write histograms to ROOT file
    h_hdp_noCut->Write();
    h_hdp_withCut->Write();
    h_hth_noCut->Write();
    h_hth_withCut->Write();
    h_hph_noCut->Write();
    h_hph_withCut->Write();
    //
    h_pdp_noCut->Write();
    h_pdp_withCut->Write();
    h_pth_noCut->Write();
    h_pth_withCut->Write();
    h_pph_noCut->Write();
    h_pph_withCut->Write();



    TString pdfName = Form("%s/Acceptance.pdf", pathOut.Data());
    c_hdp_1D->Print(Form("%s[", pdfName.Data()), "pdf");
    
    // print all pages normally
    c_hdp_1D->Print(pdfName.Data(), "pdf");
    c_hth_1D->Print(pdfName.Data(), "pdf");
    c_hph_1D->Print(pdfName.Data(), "pdf");
    c_pdp_1D->Print(pdfName.Data(), "pdf");
    c_pth_1D->Print(pdfName.Data(), "pdf");
    c_pph_1D->Print(pdfName.Data(), "pdf");
    
    c_pph_1D->Print(Form("%s]", pdfName.Data()), "pdf");

    // ----------------------------------------

    fout->Write();
    fout->Close();

}