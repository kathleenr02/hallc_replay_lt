#include "TFile.h"
#include "TH1F.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TTree.h"
#include "TChain.h"
#include "TString.h"
#include <iostream>
#include <algorithm>

using namespace std;

void DummySub()
{
    TFile *fin = NULL;
    TString pathIn = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/ROOTfiles/Analysis/PionLT";
    TString pathOut = "/lustre24/expphy/volatile/hallc/c-pionlt/kramage/HISTOGRAMS";
    gStyle->SetOptStat(0);

    int runList2[] = {16421, 16422, 16423, 16424, 16425, 16426, 16427, 16428, 16429, 16430, 16433, 16434, 16435, 16439, 16440, 16441, 16442, 16443, 16444};
    int runList[]  = {16418, 16419, 16420};

    double Q_32uA = 887.679e-3;
    double Q_32uA_dummy = 164.723e-3;
    double dummy_correction = 4.009;
    double dummy_norm = Q_32uA_dummy * dummy_correction;

    TChain *ch_prod = new TChain("T");
    for (size_t i = 0; i < sizeof(runList2)/sizeof(int); i++)
    {
        ch_prod->AddFile(Form("%s/PionLT_ProdCoin_replay_production_%i_-1.root", pathIn.Data(), runList2[i]));
    }

    TChain *ch_dummy = new TChain("T");
    for (size_t i = 0; i < sizeof(runList)/sizeof(int); i++)
    {
        ch_dummy->AddFile(Form("%s/PionLT_ProdCoin_replay_production_%i_-1.root", pathIn.Data(), runList[i]));
    }

    TFile *fout = new TFile(Form("%s/Detectors.root", pathOut.Data()), "RECREATE");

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

    TString phodo = "P.hod.goodstarttime == 1";
    TString pdp = "P.gtr.dp > -10 && P.gtr.dp < 20";
    TString pth = "abs(P.gtr.th) < 0.06";
    TString pph = "abs(P.gtr.ph) < 0.04";

    TString hhodo = "H.hod.goodstarttime == 1";
    TString hdp = "abs(H.gtr.dp) < 8";
    TString hth = "abs(H.gtr.th) < 0.08";
    TString hph = "abs(H.gtr.ph) < 0.045";

    TString rf = "RFTime.SHMS_RFtimeDist > 1.4 && RFTime.SHMS_RFtimeDist < 3.2";
    TString aero = "P.aero.npeSum > 0.2";
    TString hcal = "H.cal.etottracknorm > 0.6";
    TString hcer = "H.cer.npeSum > 2.0";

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
    allCuts += " && " + rf;
    allCuts += " && " + hcal;
    allCuts += " && " + hcer;
    allCuts += " && " + aero;

    TString promptCut = allCuts + " && abs(CTime.ePiCoinTime_ROC1-0.881) < 2.0";

    TString randomCut =
        allCuts + " && ("
        "(CTime.ePiCoinTime_ROC1-0.881 > -22 && CTime.ePiCoinTime_ROC1-0.881 < -18) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > -18 && CTime.ePiCoinTime_ROC1-0.881 < -14) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > -14 && CTime.ePiCoinTime_ROC1-0.881 < -10) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 10 && CTime.ePiCoinTime_ROC1-0.881 < 14) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 14 && CTime.ePiCoinTime_ROC1-0.881 < 18) || "
        "(CTime.ePiCoinTime_ROC1-0.881 > 18 && CTime.ePiCoinTime_ROC1-0.881 < 22)"
        ")";

    auto h_prod_prompt = new TH1F("h_prod_prompt", "Production Missing Mass;P.kin.secondary.MMpi;Counts", 300, 0.5, 1.8);
    auto h_prod_random = new TH1F("h_prod_random", "", 300, 0.5, 1.8);

    ch_prod->Project("h_prod_prompt", "P.kin.secondary.MMpi", promptCut.Data());
    ch_prod->Project("h_prod_random", "P.kin.secondary.MMpi", randomCut.Data());

    auto h_prod_random_scaled = (TH1F*)h_prod_random->Clone("h_prod_random_scaled");
    h_prod_random_scaled->Scale(1.0 / 6.0);

    auto h_prod_sub = (TH1F*)h_prod_prompt->Clone("h_prod_sub");
    h_prod_sub->Add(h_prod_random_scaled, -1.0);

    auto h_prod_sub_norm = (TH1F*)h_prod_sub->Clone("h_prod_sub_norm");
    h_prod_sub_norm->Scale(1.0 / Q_32uA);

    auto h_dummy_prompt = new TH1F("h_dummy_prompt", "Dummy Missing Mass;P.kin.secondary.MMpi;Counts", 300, 0.5, 1.8);
    auto h_dummy_random = new TH1F("h_dummy_random", "", 300, 0.5, 1.8);

    ch_dummy->Project("h_dummy_prompt", "P.kin.secondary.MMpi", promptCut.Data());
    ch_dummy->Project("h_dummy_random", "P.kin.secondary.MMpi", randomCut.Data());

    auto h_dummy_random_scaled = (TH1F*)h_dummy_random->Clone("h_dummy_random_scaled");
    h_dummy_random_scaled->Scale(1.0 / 6.0);

    auto h_dummy_sub = (TH1F*)h_dummy_prompt->Clone("h_dummy_sub");
    h_dummy_sub->Add(h_dummy_random_scaled, -1.0);

    auto h_dummy_sub_norm = (TH1F*)h_dummy_sub->Clone("h_dummy_sub_norm");
    h_dummy_sub_norm->Scale(1.0 / dummy_norm);

    auto h_final_mm = (TH1F*)h_prod_sub_norm->Clone("h_final_mm");
    h_final_mm->Add(h_dummy_sub_norm, -1.0);

    auto c_final = new TCanvas("c_final", "Final Missing Mass", 700, 500);
    c_final->cd();

    h_final_mm->SetTitle("Final Missing Mass");
    h_final_mm->GetXaxis()->SetTitle("P.kin.secondary.MMpi");
    h_final_mm->GetYaxis()->SetTitle("Events / C");

    h_final_mm->SetLineColor(kBlue + 1);
    h_final_mm->SetLineWidth(2);

    double ymax_final = std::max({h_prod_sub_norm->GetMaximum(),
                                  h_dummy_sub_norm->GetMaximum(),
                                  h_final_mm->GetMaximum()});
    if (ymax_final <= 0) ymax_final = 1.0;

    h_final_mm->SetMaximum(1.2 * ymax_final);
    h_final_mm->SetMinimum(0.0);
    h_final_mm->Draw("HIST");


    // Canvas to compare all three histograms

    auto c_compare = new TCanvas("c_compare", "Production, Dummy, Final", 700, 500);
    c_compare->cd();

    h_prod_sub_norm->SetTitle("Normalised Missing Mass");
    h_prod_sub_norm->GetXaxis()->SetTitle("P.kin.secondary.MMpi");
    h_prod_sub_norm->GetYaxis()->SetTitle("Events / C");

    double ymax_compare = std::max({h_prod_sub_norm->GetMaximum(),
                                    h_dummy_sub_norm->GetMaximum(),
                                    h_final_mm->GetMaximum()});
    if (ymax_compare <= 0) ymax_compare = 1.0;

    h_prod_sub_norm->SetMaximum(1.2 * ymax_compare);
    h_prod_sub_norm->SetMinimum(0.0);

    h_prod_sub_norm->SetLineColor(kMagenta);
    h_prod_sub_norm->SetLineWidth(2);
    h_prod_sub_norm->Draw("HIST");

    h_dummy_sub_norm->SetLineColor(kBlue + 1);
    h_dummy_sub_norm->SetLineWidth(2);
    h_dummy_sub_norm->Draw("HIST SAME");

    h_final_mm->SetLineColor(kBlack);
    h_final_mm->SetLineWidth(2);
    h_final_mm->Draw("HIST SAME");

    auto leg = new TLegend(0.20, 0.68, 0.50, 0.86);
    leg->SetBorderSize(0);
    leg->SetTextSize(0.03);
    leg->AddEntry(h_prod_sub_norm, "Production, random-subtracted", "l");
    leg->AddEntry(h_dummy_sub_norm, "Dummy, random-subtracted", "l");
    leg->AddEntry(h_final_mm, "Final", "l");
    leg->Draw();


    // ----------------------------------------
    // Plot for extracting yield

    // Neutron peak integration range
    double xlow = 0.90;
    double xhigh = 1.08;

    // Find bins
    int bin_low = h_final_mm->FindBin(xlow);
    int bin_high = h_final_mm->FindBin(xhigh);

    // Integral in that range
    double pion_yield = h_final_mm->Integral(bin_low, bin_high);

    cout << "Normalised pion yield in [" << xlow << ", " << xhigh << "] = "
        << pion_yield << endl;

    // Make a copy just for shading the integration region
    auto h_neutron_region = (TH1F*)h_final_mm->Clone("h_neutron_region");
    for (int i = 1; i <= h_neutron_region->GetNbinsX(); i++) {
        double x = h_neutron_region->GetBinCenter(i);
        if (x < xlow || x > xhigh) {
            h_neutron_region->SetBinContent(i, 0.0);
            h_neutron_region->SetBinError(i, 0.0);
        }
    }

    // Style for main histogram
    //h_final_mm->SetTitle("Missing Mass Rnd");
    h_final_mm->GetXaxis()->SetTitle("MM_{#pi}");
    h_final_mm->GetYaxis()->SetTitle("Events / C");
    h_final_mm->SetLineColor(kBlue + 1);
    h_final_mm->SetLineWidth(2);

    // Style for shaded region
    h_neutron_region->SetFillColor(kRed);
    h_neutron_region->SetFillStyle(3004);
    h_neutron_region->SetLineColor(kRed);
    h_neutron_region->SetLineWidth(1);

    // Canvas
    auto c_neutron_yield = new TCanvas("c_neutron_yield", "Neutron Peak Yield", 700, 500);
    c_neutron_yield->cd();

    double ymax_yield = h_final_mm->GetMaximum();
    if (ymax_yield <= 0) ymax_yield = 1.0;
    h_final_mm->SetMaximum(1.01 * ymax_yield);
    h_final_mm->SetMinimum(0.0);

    h_final_mm->Draw("HIST");
    h_neutron_region->Draw("HIST SAME");

    // Optional vertical lines to mark the integration window
    TLine *l_low = new TLine(xlow, 0.0, xlow, 1.01 * ymax_yield);
    TLine *l_high = new TLine(xhigh, 0.0, xhigh, 1.01 * ymax_yield);
    l_low->SetLineColor(kRed);
    l_high->SetLineColor(kRed);
    l_low->SetLineStyle(2);
    l_high->SetLineStyle(2);
    l_low->SetLineWidth(2);
    l_high->SetLineWidth(2);
    l_low->Draw("SAME");
    l_high->Draw("SAME");


    TString pdfName = Form("%s/DummySub.pdf", pathOut.Data());
    c_compare->Print(Form("%s[", pdfName.Data()), "pdf");
    c_compare->Print(pdfName.Data(), "pdf");
    c_neutron_yield->Print(pdfName.Data(), "pdf");
    c_final->Print(pdfName.Data(), "pdf");
    c_final->Print(Form("%s]", pdfName.Data()), "pdf");

    fout->Write();
    fout->Close();
}