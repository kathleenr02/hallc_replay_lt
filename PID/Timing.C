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

void Timing()
{
    // Open the file containing the tree.
    TFile *fin = NULL;
    TString pathIn = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/ROOTfiles/Analysis/PionLT";
    TString pathOut = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/HISTOGRAMS";
    gStyle->SetOptStat(0); 

    // Run lists for LD+ 1.6Q 3.8W 0.03t
    int runList[] = {16421, 16422, 16423, 16424, 16425, 16426, 16427, 16428, 16429, 16430, 16433, 16434, 16435, 16439, 16440, 16441, 16442, 16443, 16444}; // 32 uA
    // int runList[] = {16445, 16446, 16447, 16448, 16449, 16450, 16451, 16452, 16453, 16454, 16455, 16456, 16457, 16461, 16462, 16463, 16464, 16465, 16466, 16467, 16468, 16469, 16470, 16471, 16473, 16474, 16475, 16476, 16477, 16478, 16480}; // 75 uA
    // int runList[]  = {16418, 16419, 16420}; // Dummy runs for 32 uA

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
    TFile *fout = new TFile(Form("%s/piPlus.root",pathOut.Data()), "RECREATE");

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
    // allCuts += " && " + ct;
    allCuts += " && " + rf;
    allCuts += " && " + hcal;
    allCuts += " && " + hcer;
    allCuts += " && " + aero;

    // allCuts += " && " + hgc;
    // allCuts += " && " + ngc;
    // allCuts += " && " + pcal;
    // ----------------------------------------


    // Plotting
    // ----------------------------------------

    // 1D Histogram of Coin Time
    auto h_ePiCoinTime_noCut = new TH1F("h_ePiCoinTime_noCut", "e-#pi Coin Time; Coincidence Time (ns); Counts", 500, -30, 30);
    auto h_ePiCoinTime_withCut = new TH1F("h_ePiCoinTime_withCut","; Coincidence Time (ns); Counts", 500, -30, 30);
    ch->Project("h_ePiCoinTime_noCut", "CTime.ePiCoinTime_ROC1-0.881");

    ch->Project("h_ePiCoinTime_withCut", "CTime.ePiCoinTime_ROC1-0.881", allCuts.Data());

    auto c_ePiCoinTime_noCut = new TCanvas("c_ePiCoinTime_noCut", "e-#pi Coin Time", 700, 500);
    c_ePiCoinTime_noCut->cd();
    h_ePiCoinTime_noCut->SetLineColor(kBlue + 1);
    h_ePiCoinTime_noCut->Draw("HIST");

    h_ePiCoinTime_withCut->SetLineColor(kRed);
    h_ePiCoinTime_withCut->SetLineWidth(2);
    h_ePiCoinTime_withCut->Draw("HIST SAME");

    auto l_ePiCoinTime = new TLegend(0.20, 0.70, 0.45, 0.85);
    l_ePiCoinTime->SetBorderSize(0);
    l_ePiCoinTime->SetTextSize(0.03);
    l_ePiCoinTime->AddEntry(h_ePiCoinTime_noCut, "No cuts", "l");
    l_ePiCoinTime->AddEntry(h_ePiCoinTime_withCut, "All cuts", "l");
    l_ePiCoinTime->Draw();


    // RF Time
    // 1D
    auto h_ePRFTime = new TH1F("h_ePRFTime", "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    ch->Project("h_ePRFTime", "RFTime.SHMS_RFtimeDist", allCuts.Data());
    auto c_ePRFTime = new TCanvas("c_ePRFTime", "e-#pi RF Time", 700, 500);
    c_ePRFTime->cd();
    h_ePRFTime->SetLineColor(kBlue + 1);
    h_ePRFTime->Draw("HIST");

    // Annotating red dotted lines for RF time cut values
    double ymax_ = h_ePRFTime->GetMaximum();
    TLine *l1 = new TLine(1.4, 0, 1.4, ymax_);
    TLine *l2 = new TLine(3.2, 0, 3.2, ymax_);
    l1->SetLineColor(kRed); l2->SetLineColor(kRed);
    l1->SetLineStyle(2);    l2->SetLineStyle(2);
    l1->SetLineWidth(3);    l2->SetLineWidth(3);
    l1->Draw("SAME");
    l2->Draw("SAME");


    // 2D
    auto h_ePRFTime_vs_MMpi = new TH2F("h_ePRFTime_vs_MMpi",
        "e-#pi RF Time vs #pi Missing Mass; P.kin.secondary.MMpi; RFTime.SHMS_RFtimeDist",
        300, 0.0, 2.0, 300, 0, 4);

    ch->Project("h_ePRFTime_vs_MMpi",
                "RFTime.SHMS_RFtimeDist : P.kin.secondary.MMpi",
                allCuts.Data());

    auto c_ePRFTime_vs_MMpi = new TCanvas("c_ePRFTime_vs_MMpi",
                                        "e-#pi RF Time vs #pi Missing Mass",
                                        700, 500);
    c_ePRFTime_vs_MMpi->cd();
    gPad->SetLogz();
    h_ePRFTime_vs_MMpi->Draw("COLZ");

    // --- red dotted horizontal lines
    double xmin = h_ePRFTime_vs_MMpi->GetXaxis()->GetXmin();
    double xmax = h_ePRFTime_vs_MMpi->GetXaxis()->GetXmax();

    TLine *l3 = new TLine(xmin, 1.4, xmax, 1.4);
    TLine *l4 = new TLine(xmin, 3.2, xmax, 3.2);
    l3->SetLineColor(kRed); l4->SetLineColor(kRed);
    l3->SetLineStyle(2);    l4->SetLineStyle(2);
    l3->SetLineWidth(3);    l4->SetLineWidth(3);
    l3->Draw("SAME");
    l4->Draw("SAME");

    // RF Time with cumulative cuts
    TString cut_accept   = accept;
    TString cut_ct_only  = cut_accept + " && " + ct;
    TString cut_hms_only = cut_ct_only + " && " + hcal + " && " + hcer;
    TString cut_aero_only= cut_hms_only + " && " + aero;

    auto h_rf_none   = new TH1F("h_rf_none",   "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    auto h_rf_accept = new TH1F("h_rf_accept", "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    auto h_rf_ct     = new TH1F("h_rf_ct",     "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    auto h_rf_hms    = new TH1F("h_rf_hms",    "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    auto h_rf_aero   = new TH1F("h_rf_aero",   "e-#pi RF Time; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);

    ch->Project("h_rf_none",   "RFTime.SHMS_RFtimeDist");
    ch->Project("h_rf_accept", "RFTime.SHMS_RFtimeDist", cut_accept.Data());
    ch->Project("h_rf_ct",     "RFTime.SHMS_RFtimeDist", cut_ct_only.Data());
    ch->Project("h_rf_hms",    "RFTime.SHMS_RFtimeDist", cut_hms_only.Data());
    ch->Project("h_rf_aero",   "RFTime.SHMS_RFtimeDist", cut_aero_only.Data());

    auto c_rf_steps = new TCanvas("c_rf_steps", "RF Time with cumulative cuts", 700, 500);
    c_rf_steps->cd();

    h_rf_none->SetLineColor(kGray+2);
    h_rf_none->SetLineWidth(2);

    h_rf_accept->SetLineColor(kBlack);
    h_rf_accept->SetLineWidth(2);

    h_rf_ct->SetLineColor(kGreen + 2);
    h_rf_ct->SetLineWidth(2);

    h_rf_hms->SetLineColor(kBlue + 1);
    h_rf_hms->SetLineWidth(2);

    h_rf_aero->SetLineColor(kMagenta + 1);
    h_rf_aero->SetLineWidth(2);

    double ymax_rf = std::max({h_rf_none->GetMaximum(),
                            h_rf_accept->GetMaximum(),
                            h_rf_ct->GetMaximum(),
                            h_rf_hms->GetMaximum(),
                            h_rf_aero->GetMaximum()});

    h_rf_none->SetMaximum(1.15 * ymax_rf);
    h_rf_none->Draw("HIST");
    h_rf_accept->Draw("HIST SAME");
    h_rf_ct->Draw("HIST SAME");
    h_rf_hms->Draw("HIST SAME");
    h_rf_aero->Draw("HIST SAME");

    TLine *l1_ = new TLine(1.2, 0, 1.2, 1.15 * ymax_rf);
    TLine *l2_ = new TLine(3.3, 0, 3.3, 1.15 * ymax_rf);
    l1_->SetLineColor(kRed); l2_->SetLineColor(kRed);
    l1_->SetLineStyle(2);    l2_->SetLineStyle(2);
    l1_->SetLineWidth(3);    l2_->SetLineWidth(3);
    l1_->Draw("SAME");
    l2_->Draw("SAME");

    auto leg_rf = new TLegend(0.18, 0.60, 0.45, 0.86);
    leg_rf->SetBorderSize(0);
    leg_rf->SetTextSize(0.03);
    leg_rf->AddEntry(h_rf_none,   "No cuts", "l");
    leg_rf->AddEntry(h_rf_accept, "Acceptance only", "l");
    leg_rf->AddEntry(h_rf_ct,     "Acceptance + CT", "l");
    leg_rf->AddEntry(h_rf_hms,    "Acceptance + CT + HMS PID", "l");
    leg_rf->AddEntry(h_rf_aero,   "Acceptance + CT + HMS PID + Aero", "l");
    leg_rf->Draw();

    // 1D histogram of Coin Time with cuts
    auto c_ePiCoinTime_withCutOnly = new TCanvas("c_ePiCoinTime_withCutOnly",
                                                "e-#pi Coin Time (All cuts only)",
                                                700, 500);

    auto h_ePiCoinTime_withCutOnly = new TH1F("h_ePiCoinTime_withCutOnly",
                                            "e-#pi Coin Time (with cuts); CTime.ePiCoinTime_ROC1-0.881; Counts",
                                            500, -30, 30);

    ch->Project("h_ePiCoinTime_withCutOnly",
                "CTime.ePiCoinTime_ROC1-0.881",
                allCuts.Data());

    c_ePiCoinTime_withCutOnly->cd();

    // Full
    h_ePiCoinTime_withCutOnly->SetLineColor(kBlue);
    h_ePiCoinTime_withCutOnly->Draw("HIST");

    // Prompt window
    TString promptCut = allCuts + " && abs(CTime.ePiCoinTime_ROC1-0.881) < 2.0";

    auto h_prompt = new TH1F("h_prompt","",500,-30,30);
    ch->Project("h_prompt","CTime.ePiCoinTime_ROC1-0.881",promptCut.Data());

    h_prompt->SetLineColor(kMagenta);
    h_prompt->SetLineWidth(2);
    h_prompt->Draw("HIST SAME");

    // Random windows
    TString randomCut =
        allCuts + " && ("
        "(CTime.ePiCoinTime_ROC1-0.881 > -22 && CTime.ePiCoinTime_ROC1-0.881 < -18) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > -18 && CTime.ePiCoinTime_ROC1-0.881 < -14) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > -14 && CTime.ePiCoinTime_ROC1-0.881 < -10) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 10 && CTime.ePiCoinTime_ROC1-0.881 < 14) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 14 && CTime.ePiCoinTime_ROC1-0.881 < 18) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 18 && CTime.ePiCoinTime_ROC1-0.881 < 22)"
        ")";

    auto h_random = new TH1F("h_random","",500, -30, 30);
    ch->Project("h_random","CTime.ePiCoinTime_ROC1-0.881",randomCut.Data());

    h_random->SetLineColor(kGreen + 1);
    h_random->SetLineWidth(2);
    h_random->Draw("HIST SAME");

    // Legend
    auto l_ePiCoinTime_ = new TLegend(0.20, 0.70, 0.45, 0.85);
    l_ePiCoinTime_->SetBorderSize(0);
    l_ePiCoinTime_->SetTextSize(0.03);
    l_ePiCoinTime_->AddEntry(h_ePiCoinTime_withCutOnly, "CT with cuts", "l");
    l_ePiCoinTime_->AddEntry(h_prompt, "CT prompt", "l");
    l_ePiCoinTime_->AddEntry(h_random, "CT randoms", "l");
    l_ePiCoinTime_->Draw();


    // 1D Histogram of Missing Mass
    TString cut_prompt = promptCut;
    TString cut_random = randomCut;

    auto h_MMpi_prompt = new TH1F("h_MMpi_prompt", "#pi+ Missing Mass; P.kin.secondary.MMpi; Counts", 500, 0.0, 2.0);
    auto h_MMpi_random = new TH1F("h_MMpi_random", "", 500, 0.0, 2.0);

    ch->Project("h_MMpi_prompt", "P.kin.secondary.MMpi", cut_prompt.Data());
    ch->Project("h_MMpi_random", "P.kin.secondary.MMpi", cut_random.Data());

    // Scale randoms to prompt width
    auto h_MMpi_random_scaled = (TH1F*)h_MMpi_random->Clone("h_MMpi_random_scaled");
    h_MMpi_random_scaled->Scale(1.0/6.0);

    // Subtracted
    auto h_MMpi_sub = (TH1F*)h_MMpi_prompt->Clone("h_MMpi_sub");
    h_MMpi_sub->Add(h_MMpi_random_scaled, -1.0);

    // Define integration range
    double xlow = 0.45;
    double xhigh = 0.85;

    // Find corresponding bins
    int bin_low = h_MMpi_sub->FindBin(xlow);
    int bin_high = h_MMpi_sub->FindBin(xhigh);

    // Compute integral
    double integral = h_MMpi_sub->Integral(bin_low, bin_high);
    // Print result
    cout << "Integral of h_MMpi_sub from " << xlow << " to " << xhigh
        << " = " << integral << endl;



    // Canvas
    auto c_MMpi = new TCanvas("c_MMpi", "#pi+ Missing Mass", 700, 500);
    c_MMpi->cd();

    double ymax = std::max({h_MMpi_prompt->GetMaximum(),
                        h_MMpi_random_scaled->GetMaximum(),
                        h_MMpi_sub->GetMaximum()});
    h_MMpi_prompt->SetMaximum(1.15*ymax);
    h_MMpi_prompt->SetMinimum(-0.1 * ymax);

    h_MMpi_prompt->SetLineColor(kMagenta);
    h_MMpi_prompt->SetLineWidth(2);
    h_MMpi_prompt->Draw("HIST");

    h_MMpi_random_scaled->SetLineColor(kGreen+1);
    h_MMpi_random_scaled->SetLineWidth(2);
    h_MMpi_random_scaled->Draw("HIST SAME");

    h_MMpi_sub->SetLineColor(kBlack);
    h_MMpi_sub->SetLineWidth(2);
    h_MMpi_sub->Draw("HIST SAME");

    cout << "Minimum (subtracted) = " << h_MMpi_sub->GetMinimum() << endl;

    // Legend
    auto l_MMpi = new TLegend(0.20, 0.72, 0.45, 0.86);
    l_MMpi->SetBorderSize(0);
    l_MMpi->SetTextSize(0.03);
    l_MMpi->AddEntry(h_MMpi_prompt, "Prompt", "l");
    l_MMpi->AddEntry(h_MMpi_random_scaled, "Random (scaled)", "l");
    l_MMpi->AddEntry(h_MMpi_sub, "Random subtracted", "l");
    l_MMpi->Draw();


    // 2D Histogram of coin time vs pion missing mass
    auto h_ct_vs_mm_noCut = new TH2F("h_ct_vs_mm_noCut", "e-#pi Coin Time vs #pi Missing Mass (no cuts); CTime.ePiCoinTime_ROC1-0.881; P.kin.secondary.MMpi",
                                    300, -60, 150,
                                    300, 0.0, 2.0);
    ch->Project("h_ct_vs_mm_noCut","P.kin.secondary.MMpi : CTime.ePiCoinTime_ROC1-0.881");

    auto c_ct_vs_mm_noCut = new TCanvas("c_ct_vs_mm_noCut", "e-#pi Coin Time vs #pi Missing Mass (no cuts)", 700, 500);
    c_ct_vs_mm_noCut->cd();
    h_ct_vs_mm_noCut->Draw("COLZ");

    // 2D Histogram of coin time vs pion missing mass (with cuts)
    auto h_ct_vs_mm_withCut = new TH2F("h_ct_vs_mm_withCut",
                                    "e-#pi Coin Time vs #pi Missing Mass (with cuts); CTime.ePiCoinTime_ROC1-0.881; P.kin.secondary.MMpi",
                                    300, -30, 30,
                                    300, 0.0, 2.0);
    ch->Project("h_ct_vs_mm_withCut","P.kin.secondary.MMpi : CTime.ePiCoinTime_ROC1-0.881",allCuts.Data());
    auto c_ct_vs_mm_withCut = new TCanvas("c_ct_vs_mm_withCut","e-#pi Coin Time vs #pi Missing Mass (with cuts)",700, 500);
    c_ct_vs_mm_withCut->cd();
    h_ct_vs_mm_withCut->Draw("COLZ");


    // Normalised random subtracted yield

    double Q_prod = 887.679; // mC

    auto h_MMpi_sub_norm = (TH1F*)h_MMpi_sub->Clone("h_MMpi_sub_norm");
    h_MMpi_sub_norm->Scale(1.0 / Q_prod);


    auto c_MMpi_norm = new TCanvas("c_MMpi_norm", "Normalised Production Counts", 700, 500);
    c_MMpi_norm->cd();

    h_MMpi_sub_norm->SetTitle("Normalised Production Counts");
    h_MMpi_sub_norm->GetXaxis()->SetTitle("P.kin.secondary.MMpi");
    h_MMpi_sub_norm->GetYaxis()->SetTitle("Counts / mC");
    h_MMpi_sub_norm->SetLineColor(kBlue + 1);
    h_MMpi_sub_norm->SetLineWidth(2);

    double ymax_norm = h_MMpi_sub_norm->GetMaximum();
    if (ymax_norm <= 0) ymax_norm = 1.0;

    h_MMpi_sub_norm->SetMaximum(1.10 * ymax_norm);
    h_MMpi_sub_norm->SetMinimum(0.0);

    h_MMpi_sub_norm->Draw("HIST");

    auto l_MMpi_norm = new TLegend(0.20, 0.72, 0.45, 0.86);
    l_MMpi_norm->SetBorderSize(0);
    l_MMpi_norm->SetTextSize(0.03);
    l_MMpi_norm->AddEntry(h_MMpi_sub_norm, "Normalised", "l");
    l_MMpi_norm->Draw();


    // ----------------------------------------
    // Saving outputs
    // ----------------------------------------

    // Write histograms to ROOT file
    h_ePiCoinTime_noCut->Write();
    //h_ePiCoinTime_withCut->Write();
    h_ePRFTime->Write();
    h_ePRFTime_vs_MMpi->Write();
    h_MMpi_prompt->Write();
    h_MMpi_random->Write();
    h_MMpi_sub->Write();
    h_ct_vs_mm_noCut->Write();
    h_ct_vs_mm_withCut->Write();

    // Write to ROOT file
    auto h_coin = (TH1*)gDirectory->Get("h_coin");
    if(h_coin) h_coin->Write();
    auto h_mm = (TH1*)gDirectory->Get("h_mm");
    if(h_mm) h_mm->Write();

    // Print all plots to a single PDF
    TString pdfName = Form("%s/piplus_plots.pdf", pathOut.Data());
    c_ePiCoinTime_noCut->Print(Form("%s[", pdfName.Data()), "pdf");  // open PDF
    c_ePiCoinTime_noCut->Print(pdfName.Data(), "pdf");
    c_ePRFTime->Print(pdfName.Data(), "pdf");
    c_ePRFTime_vs_MMpi->Print(pdfName.Data(), "pdf");
    c_rf_steps->Print(pdfName.Data(), "pdf");
    c_ct_vs_mm_noCut->Print(pdfName.Data(), "pdf");
    c_ct_vs_mm_withCut->Print(pdfName.Data(), "pdf");
    c_ePiCoinTime_withCutOnly->Print(pdfName.Data(), "pdf");
    c_MMpi->Print(pdfName.Data(), "pdf");
    c_MMpi_norm->Print(pdfName.Data(), "pdf"); 
    c_MMpi_norm->Print(Form("%s]", pdfName.Data()), "pdf");  // close PDF


    // Individual ROOT canvases
    c_ePiCoinTime_noCut->Print(Form("%s/c_ePiCoinTime_noCut.root", pathOut.Data()), "root");
    c_ePRFTime->Print(Form("%s/c_ePRFTime.root", pathOut.Data()), "root");
    c_ePRFTime_vs_MMpi->Print(Form("%s/c_ePRFTime_vs_MMpi.root", pathOut.Data()), "root");
    c_ct_vs_mm_noCut->Print(Form("%s/c_ct_vs_mm_noCut.root", pathOut.Data()), "root");
    c_ct_vs_mm_withCut->Print(Form("%s/c_ct_vs_mm_withCut.root", pathOut.Data()), "root");
    c_MMpi->Print(Form("%s/c_MMpi.root", pathOut.Data()), "root");

    // ----------------------------------------

    fout->Write();
    fout->Close();

}
