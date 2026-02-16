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

void ld2_minus()
{
    // Open the file containing the tree.
    TFile *fin = NULL;
    TString pathIn = "/SG8TB/arghadas/";
    TString pathOut = "/SG8TB/arghadas/NKS/plots_minus";

    //int runList[] = {15091,15092,15093,15094}; // LD2+
    int runList[] = {15985,15986,15987,15988}; // LD2-
    TChain *ch = new TChain("T");
    for (size_t i = 0; i < sizeof(runList)/sizeof(int); i++)
    {
        ch->AddFile(Form("%s/Full_coin_replay_%i_-1.root", pathIn.Data(), runList[i]));
    }

    if(ch == nullptr)
        cout<<"something went wrong! abort!"<<endl;
    
    //Save histograms to output ROOT file
    TFile *fout = new TFile(Form("%s/ld2.root",pathOut.Data()), "RECREATE");

    gStyle->SetPalette(kRainBow); // choose different color pallet
    gStyle->SetCanvasPreferGL(kTRUE); // Enable OpenGL rendering for 3D plots
    // gStyle->SetOptStat("e"); // remove stat box
    gStyle->SetOptStat(0); // remove stat box 
    gStyle->SetOptFit(1);
    gStyle->SetTitleSize(.05, "xyz");
    gStyle->SetTitleOffset(1.4, "xy");
    gStyle->SetLabelSize(.05, "xyz");
    gStyle->SetPadTopMargin(0.12);
    gStyle->SetPadBottomMargin(0.15);
    gStyle->SetPadRightMargin(0.17); // 2d:0.17 , 1d:0.05
    gStyle->SetPadLeftMargin(0.16);  // 2d:0.16, 1d:0.15
    gStyle->SetLineWidth(2);

    // ---------------------------------------

    // ----------- Pi+
    TString aero = ""; 
    TString hgc = "";
    TString hcal = "H.cal.etottracknorm > 0.7";
    TString hcer = "H.cer.npeSum > 2.0";
    TString rf = "RFTime.SHMS_RFtimeDist > 1.5 && RFTime.SHMS_RFtimeDist < 3.0";
    TString pcal = "P.cal.etottracknorm < 0.8";
    TString ngc = "P.ngcer.npeSum < 2.4";
    TString ct = "(CTime.ePiCoinTime_ROC1-62.87) > -2.0 && (CTime.ePiCoinTime_ROC1-62.87) < 2.0";


    //----ePiCoinTime
    auto h_ePicoinTime = new TH1F("h_ePicoinTime", "; CTime.ePiCoinTime_ROC1; Counts", 500, -70, 120);
    ch->Project("h_ePicoinTime", "CTime.ePiCoinTime_ROC1");
    auto c_ePicoinTime = new TCanvas("c_ePicoinTime", "Pion-Electron CoinTIme (before cuts)", 600, 400);
    c_ePicoinTime->cd();
    h_ePicoinTime->SetMinimum(0.0);
    h_ePicoinTime->SetLineColor(kBlack);
    h_ePicoinTime->Draw();
    auto l_ePicoinTime = new TLegend(0.25, 0.75, 0.45, 0.86);
    l_ePicoinTime->SetTextSize(0.02);
    l_ePicoinTime->SetBorderSize(0);
    l_ePicoinTime->AddEntry(h_ePicoinTime, "no cut", "l");
    l_ePicoinTime->Draw();
    h_ePicoinTime->Write();
    c_ePicoinTime->Print(Form("%s/c_ePicoinTime.root", pathOut.Data()),"root");
    c_ePicoinTime->Print(Form("%s/c_ePicoinTime.pdf", pathOut.Data()),"pdf");

    //---RF time precut
    auto h_Prftime = new TH1F("h_Prftime", "; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    ch->Project("h_Prftime", "RFTime.SHMS_RFtimeDist");
    auto c_Prftime = new TCanvas("c_Prftime", "SHMS RF Time (befor cuts)", 600, 400);
    c_Prftime->cd();
    h_Prftime->SetMinimum(0.0);
    h_Prftime->SetLineColor(kBlack);
    h_Prftime->Draw();
    auto l_Prftime = new TLegend(0.25, 0.75, 0.45, 0.86);
    l_Prftime->SetTextSize(0.02);
    l_Prftime->SetBorderSize(0);
    l_Prftime->AddEntry(h_Prftime, "no cut", "l");
    l_Prftime->Draw();
    h_Prftime->Write();
    c_Prftime->Print(Form("%s/c_Prftime.root", pathOut.Data()),"root");
    c_Prftime->Print(Form("%s/c_Prftime.pdf", pathOut.Data()),"pdf");

    //-----RF TIme aftercuts
    auto h_Prftimeline_noCut = new TH1F("h_Prftimeline_noCut", "; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    auto h_Prftimeline_withCut = new TH1F("h_Prftimeline_withCut", "; RFTime.SHMS_RFtimeDist; Counts", 500, 0, 4);
    ch->Project("h_Prftimeline_noCut", "RFTime.SHMS_RFtimeDist");
    ch->Project("h_Prftimeline_withCut", "RFTime.SHMS_RFtimeDist");
    auto c_Prftimeline = new TCanvas("c_Prftimeline", "SHMS RF TIme (with Cuts)", 600, 400);
    c_Prftimeline->cd();
    h_Prftimeline_noCut->SetLineColor(kBlack);
    h_Prftimeline_noCut->SetLineStyle(2);
    h_Prftimeline_noCut->SetLineWidth(2);
    h_Prftimeline_withCut->SetLineColor(kRed); // Red for with cuts
    h_Prftimeline_withCut->SetLineWidth(2);
    h_Prftimeline_noCut->Draw("HIST");
    h_Prftimeline_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_Prftimeline = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_Prftimeline->SetTextSize(0.03);
    l_Prftimeline->SetBorderSize(0);
    l_Prftimeline->AddEntry(h_Prftimeline_noCut, "No cuts", "l");
    l_Prftimeline->AddEntry(h_Prftimeline_withCut, "With cuts", "l");
    l_Prftimeline->Draw();
    h_Prftimeline_noCut->Write();
    h_Prftimeline_withCut->Write();
    c_Prftimeline->Print(Form("%s/c_Prftime.lineroot", pathOut.Data()), "root");
    c_Prftimeline->Print(Form("%s/c_Prftimeline.pdf", pathOut.Data()), "pdf");

    // ---- ePiCoinTime Vs. MMpi before cuts
    auto h_ePiCoinTimeVsMMpi_precut = new TH2D("h_ePiCoinTimeVsMMpi_precut", 
        "; P.kin.secondary.MMpi; CTime.ePiCoinTime_ROC1", 
        300, 0.0, 2.02, 
        300, -20, 100);

    // ---- ePiCoinTime Vs. MMpi after cuts
    auto h_ePiCoinTimeVsMMpi = new TH2D("h_ePiCoinTimeVsMMpi", "; P.kin.secondary.MMpi; CTime.ePiCoinTime_ROC1", 300, 0.0, 2.0, 300, -50, 60);
    ch->Project("h_ePiCoinTimeVsMMpi", "CTime.ePiCoinTime_ROC1 - 62.82 :P.kin.secondary.MMpi");//
    auto c_ePiCoinTimeVsMMpi = new TCanvas("c_ePiCoinTimeVsMMpi", "ELectron-Pion CointTIme VS MMpi (after cuts)", 600, 400);
    c_ePiCoinTimeVsMMpi->cd();
    c_ePiCoinTimeVsMMpi->SetLogz();
    h_ePiCoinTimeVsMMpi->Draw("colz");
    h_ePiCoinTimeVsMMpi->Write();
    c_ePiCoinTimeVsMMpi->Print(Form("%s/c_ePiCoinTimeVsMMpi.root", pathOut.Data()),"root");
    c_ePiCoinTimeVsMMpi->Print(Form("%s/c_ePiCoinTimeVsMMpi.pdf", pathOut.Data()),"pdf");

    //ePiCoinTime after cuts
    auto h_ePiCoinTimeline_noCut = new TH1F("h_ePiCoinTimeline_noCut", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutaero = new TH1F("h_ePiCoinTimeline_withCutaero", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutHGC = new TH1F("h_ePiCoinTimeline_withCutHGC", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutHcal = new TH1F("h_ePiCoinTimeline_withCutHcal", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutHcer = new TH1F("h_ePiCoinTimeline_withCutHcer", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutNGC = new TH1F("h_ePiCoinTimeline_withCutNGC", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutPcal = new TH1F("h_ePiCoinTimeline_withCutPcal", ";CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutRFtime = new TH1F("h_ePiCoinTimeline_withCutRFtime", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    auto h_ePiCoinTimeline_withCutfinal = new TH1F("h_ePiCoinTimeline_withCutfinal", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    //auto h_ePiCoinTimeline_withCut = new TH1F("h_ePiCoinTimeline_withCut", "; CTime.ePiCoinTime_ROC1; Counts", 500, -30, 100);
    ch->Project("h_ePiCoinTimeline_noCut", "CTime.ePiCoinTime_ROC1");//H.cal.etottracknorm< 1 && P.aero.npeSum>0.5 && P.hgcer.npeSum>0.8 && H.cer.npeSum > 0.7
    ch->Project("h_ePiCoinTimeline_withCutaero", "CTime.ePiCoinTime_ROC1", "P.aero.npeSum > 2");
    ch->Project("h_ePiCoinTimeline_withCutHGC", "CTime.ePiCoinTime_ROC1", "P.hgcer.npeSum > 2");
    ch->Project("h_ePiCoinTimeline_withCutHcal", "CTime.ePiCoinTime_ROC1", "H.cal.etottracknorm > 0.84");
    ch->Project("h_ePiCoinTimeline_withCutHcer", "CTime.ePiCoinTime_ROC1", "H.cer.npeSum > 4");
    ch->Project("h_ePiCoinTimeline_withCutNGC", "CTime.ePiCoinTime_ROC1", "P.ngcer.npeSum < 3");
    ch->Project("h_ePiCoinTimeline_withCutPcal", "CTime.ePiCoinTime_ROC1", "P.cal.etottracknorm < 1.0"); 
    ch->Project("h_ePiCoinTimeline_withCutRFtime", "CTime.ePiCoinTime_ROC1", "RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77"); 
    ch->Project("h_ePiCoinTimeline_withCutfinal", "CTime.ePiCoinTime_ROC1", " P.aero.npeSum > 2.0 && P.hgcer.npeSum > 2.0 && H.cal.etottracknorm > 0.9 && H.cal.etottracknorm < 1.12 && H.cer.npeSum > 4.5 && P.cal.etottracknorm < 1.0 && P.ngcer.npeSum < 2.8 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 3");
    auto c_ePiCoinTimeline = new TCanvas("c_ePiCoinTimeline", "Electron-Pion Cointime (with Cuts)", 600, 400);
    c_ePiCoinTimeline->cd();
    h_ePiCoinTimeline_noCut->SetLineColor(kBlack);
    h_ePiCoinTimeline_noCut->SetLineStyle(2);
    h_ePiCoinTimeline_noCut->SetLineWidth(2);
    h_ePiCoinTimeline_withCutaero->SetLineColor(kRed);
    h_ePiCoinTimeline_withCutaero->SetLineWidth(2);
    h_ePiCoinTimeline_withCutHGC->SetLineColor(kPink);
    h_ePiCoinTimeline_withCutHGC->SetLineWidth(2);
    h_ePiCoinTimeline_withCutHcal->SetLineColor(kBlue);
    h_ePiCoinTimeline_withCutHcal->SetLineWidth(2);
    h_ePiCoinTimeline_withCutHcer->SetLineColor(kGreen);
    h_ePiCoinTimeline_withCutHcer->SetLineWidth(2);
    h_ePiCoinTimeline_withCutNGC->SetLineColor(kOrange);
    h_ePiCoinTimeline_withCutNGC->SetLineWidth(2);
    h_ePiCoinTimeline_withCutPcal->SetLineColor(kYellow);
    h_ePiCoinTimeline_withCutPcal->SetLineWidth(2);
    h_ePiCoinTimeline_withCutRFtime->SetLineColor(kBlack);
    h_ePiCoinTimeline_withCutRFtime->SetLineWidth(2);
    h_ePiCoinTimeline_withCutfinal->SetLineColor(kMagenta);
    h_ePiCoinTimeline_withCutfinal->SetLineWidth(2);
    h_ePiCoinTimeline_noCut->Draw("HIST");
    h_ePiCoinTimeline_withCutaero->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutHGC->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutHcal->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutHcer->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutNGC->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutPcal->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutRFtime->Draw("HIST SAME");
    h_ePiCoinTimeline_withCutfinal->Draw("HIST SAME");
    auto l_ePiCoinTimeline = new TLegend(0.6, 0.7, 0.9, 0.85);
    l_ePiCoinTimeline->SetTextSize(0.02);
    l_ePiCoinTimeline->SetBorderSize(0);
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_noCut, "No cuts", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutaero, "With cuts Aero", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutHGC, "With cuts HGC", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutHcal, "With cuts Hcal", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutHcer, "With cuts Hcer", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutNGC, "With cuts NGC", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutPcal, "With cuts Pcal", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutRFtime, "With cuts Rftime", "l");
    l_ePiCoinTimeline->AddEntry(h_ePiCoinTimeline_withCutfinal, "With cuts", "l");
    l_ePiCoinTimeline->Draw();
    h_ePiCoinTimeline_noCut->Write();
    h_ePiCoinTimeline_withCutaero->Write();
    h_ePiCoinTimeline_withCutHGC->Write();
    h_ePiCoinTimeline_withCutHcal->Write();
    h_ePiCoinTimeline_withCutHcer->Write();
    h_ePiCoinTimeline_withCutNGC->Write();
    h_ePiCoinTimeline_withCutPcal->Write();
    h_ePiCoinTimeline_withCutRFtime->Write();
    h_ePiCoinTimeline_withCutfinal->Write();
    c_ePiCoinTimeline->Print(Form("%s/c_ePiCoinTimeline.root", pathOut.Data()), "root");
    c_ePiCoinTimeline->Print(Form("%s/c_ePiCoinTimeline.pdf", pathOut.Data()), "pdf");

    //shifted
    auto h_ePiCoinTimeshift_noCut = new TH1F("h_ePiCoinTimeshift_noCut", "; CTime.ePiCoinTime_ROC1; Counts", 500, -55, 100);
    auto h_ePiCoinTimeshift_withCut = new TH1F("h_ePiCoinTimeshift_withCut", "; CTime.ePiCoinTime_ROC1; Counts", 500, -55, 100);
    ch->Project("h_ePiCoinTimeshift_noCut", "CTime.ePiCoinTime_ROC1 - 62.87");
    ch->Project("h_ePiCoinTimeshift_withCut", "CTime.ePiCoinTime_ROC1 - 62.87", "P.cal.etottracknorm < 0.8 && RFTime.SHMS_RFtimeDist > 1.5 && RFTime.SHMS_RFtimeDist < 3 && P.ngcer.npeSum < 3.0");
    auto c_ePiCoinTimeshift = new TCanvas("c_ePiCoinTimeshift", "ELectron-Pion CointTIme VS MMpi (peak shift to 0)", 600, 400);
    c_ePiCoinTimeshift->cd();
    h_ePiCoinTimeshift_noCut->SetLineColor(kBlack);
    h_ePiCoinTimeshift_noCut->SetLineStyle(2);
    h_ePiCoinTimeshift_noCut->SetLineWidth(2);
    h_ePiCoinTimeshift_withCut->SetLineColor(kRed); // Red for with cuts
    h_ePiCoinTimeshift_withCut->SetLineWidth(2);
    h_ePiCoinTimeshift_noCut->Draw("HIST");
    h_ePiCoinTimeshift_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_ePiCoinTimeshift = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_ePiCoinTimeshift->SetTextSize(0.03);
    l_ePiCoinTimeshift->SetBorderSize(0);
    l_ePiCoinTimeshift->AddEntry(h_ePiCoinTimeshift_noCut, "No cuts", "l");
    l_ePiCoinTimeshift->AddEntry(h_ePiCoinTimeshift_withCut, "With cuts", "l");
    l_ePiCoinTimeshift->Draw();
    h_ePiCoinTimeshift_noCut->Write();
    h_ePiCoinTimeshift_withCut->Write();
    c_ePiCoinTimeshift->Print(Form("%s/c_ePiCoinTimeshift.root", pathOut.Data()), "root");
    c_ePiCoinTimeshift->Print(Form("%s/c_ePiCoinTimeshift.pdf", pathOut.Data()), "pdf");
    
    // --- Missing Mass
    auto h_MMpi_withCutct = new TH1F("h_MMpi_withCutct", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpi_withCutHcal = new TH1F("h_MMpi_withCutHcal", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpi_withCutHcer = new TH1F("h_MMpi_withCutHcer", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpi_withCutNGC = new TH1F("h_MMpi_withCutNGC", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpi_withCutPcal = new TH1F("h_MMpi_withCutPcal", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpi_withCutRFtime = new TH1F("h_MMpi_withCutRFtime", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    //auto h_MMpi_withCut = new TH1F("h_MMpi_withCut", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    ch->Project("h_MMpi_withCutct", "P.kin.secondary.MMpi", (ct).Data());
    ch->Project("h_MMpi_withCutHcal", "P.kin.secondary.MMpi", (ct + "&&" + hcal).Data());
    ch->Project("h_MMpi_withCutHcer", "P.kin.secondary.MMpi", (ct + "&&" + hcer + "&&" + hcal).Data());
    ch->Project("h_MMpi_withCutNGC", "P.kin.secondary.MMpi", (ct + "&&" + ngc + "&&" + hcer + "&&" + hcal).Data());
    ch->Project("h_MMpi_withCutPcal", "P.kin.secondary.MMpi", (ct + "&&" + pcal + "&&" + ngc + "&&" + hcer + "&&" + hcal).Data()); 
    ch->Project("h_MMpi_withCutRFtime", "P.kin.secondary.MMpi", (ct + "&&" + rf+ "&&" + pcal + "&&" + ngc + "&&" + hcer + "&&" + hcal).Data()); 
    auto c_MMpi = new TCanvas("c_MMpi", "MMpi (with Cuts)", 600, 400);
    c_MMpi->cd();
    h_MMpi_withCutct->SetLineColor(kPink);
    h_MMpi_withCutct->SetLineWidth(2);
    h_MMpi_withCutHcal->SetLineColor(kBlue);
    h_MMpi_withCutHcal->SetLineWidth(2);
    h_MMpi_withCutHcer->SetLineColor(kGreen);
    h_MMpi_withCutHcer->SetLineWidth(2);
    h_MMpi_withCutNGC->SetLineColor(kOrange);
    h_MMpi_withCutNGC->SetLineWidth(2);
    h_MMpi_withCutPcal->SetLineColor(kRed);
    h_MMpi_withCutPcal->SetLineWidth(2);
    h_MMpi_withCutRFtime->SetLineColor(kBlack);
    h_MMpi_withCutRFtime->SetLineWidth(2);
    h_MMpi_withCutct->Draw("HIST");
    h_MMpi_withCutHcal->Draw("HIST SAME");
    h_MMpi_withCutHcer->Draw("HIST SAME");
    h_MMpi_withCutNGC->Draw("HIST SAME");
    h_MMpi_withCutPcal->Draw("HIST SAME");
    h_MMpi_withCutRFtime->Draw("HIST SAME");
    auto l_MMpi = new TLegend(0.6, 0.7, 0.9, 0.85);
    l_MMpi->SetTextSize(0.02);
    l_MMpi->SetBorderSize(0);
    l_MMpi->AddEntry(h_MMpi_withCutct, "With cuts Cointime", "l");
    l_MMpi->AddEntry(h_MMpi_withCutHcal, "With cuts Hcal", "l");
    l_MMpi->AddEntry(h_MMpi_withCutHcer, "With cuts Hcer", "l");
    l_MMpi->AddEntry(h_MMpi_withCutNGC, "With cuts NGC", "l");
    l_MMpi->AddEntry(h_MMpi_withCutPcal, "With cuts Pcal", "l");
    l_MMpi->AddEntry(h_MMpi_withCutRFtime, "With cuts Rftime", "l");
    l_MMpi->Draw();
    h_MMpi_withCutct->Write();
    h_MMpi_withCutHcal->Write();
    h_MMpi_withCutHcer->Write();
    h_MMpi_withCutNGC->Write();
    h_MMpi_withCutPcal->Write();
    h_MMpi_withCutRFtime->Write();
    c_MMpi->Print(Form("%s/c_MMpi.root", pathOut.Data()), "root");
    c_MMpi->Print(Form("%s/c_MMpi.pdf", pathOut.Data()), "pdf");

    //----MMpi final cut
    auto h_MMpifinal_noCut = new TH1F("h_MMpifinal_noCut", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    auto h_MMpifinal_withCut = new TH1F("h_MMpifinal_withCut", "; P.kin.secondary.MMpi; Counts", 500, 0.1, 2.1);
    ch->Project("h_MMpifinal_noCut", "P.kin.secondary.MMpi");
    ch->Project("h_MMpifinal_withCut", "P.kin.secondary.MMpi");//ct+"&&" + hcal + "&&" + hcer + "&&" + rf
    auto c_MMpifinal = new TCanvas("c_MMpifinal", "MMpi cut", 600, 400);
    c_MMpifinal->cd();
    h_MMpifinal_noCut->SetLineColor(kBlack);
    h_MMpifinal_noCut->SetLineStyle(2);
    h_MMpifinal_noCut->SetLineWidth(2);
    h_MMpifinal_withCut->SetLineColor(kRed); // Red for with cuts
    h_MMpifinal_withCut->SetLineWidth(2);
    h_MMpifinal_noCut->Draw("HIST");
    h_MMpifinal_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_MMpifinal = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_MMpifinal->SetTextSize(0.03);
    l_MMpifinal->SetBorderSize(0);
    l_MMpifinal->AddEntry(h_MMpifinal_noCut, "No cuts", "l");
    l_MMpifinal->AddEntry(h_MMpifinal_withCut, "With cuts", "l");
    l_MMpifinal->Draw();
    h_MMpifinal_noCut->Write();
    h_MMpifinal_withCut->Write();
    c_MMpifinal->Print(Form("%s/c_MMpifinal.root", pathOut.Data()), "root");
    c_MMpifinal->Print(Form("%s/c_MMpifinal.pdf", pathOut.Data()), "pdf");

    //----h.cer.npeSum
    auto h_HMSgas_noCut = new TH1F("h_HMSgas_noCut", "; H.cer.npeSum; Counts", 500, 0, 18);
    auto h_HMSgas_withCut = new TH1F("h_HMSgas_withCut", "; H.cer.npeSum; Counts", 500, 0, 18);
    ch->Project("h_HMSgas_noCut", "H.cer.npeSum");
    ch->Project("h_HMSgas_withCut", "H.cer.npeSum", "P.hgcer.npeSum > 0.7 && H.cal.etottracknorm > 0.9 && H.cal.etottracknorm < 1.12 && P.cal.etottracknorm < 1.0 && P.ngcer.npeSum < 2.8 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77");
    auto c_HMSgas = new TCanvas("c_HMSgas", "HMS Cer", 600, 400);
    c_HMSgas->cd();
    h_HMSgas_noCut->SetLineColor(kBlack);
    h_HMSgas_noCut->SetLineStyle(2);
    h_HMSgas_noCut->SetLineWidth(2);
    h_HMSgas_withCut->SetLineColor(kRed); // Red for with cuts
    h_HMSgas_withCut->SetLineWidth(2);
    h_HMSgas_noCut->Draw("HIST");
    h_HMSgas_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_HMSgas = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_HMSgas->SetTextSize(0.03);
    l_HMSgas->SetBorderSize(0);
    l_HMSgas->AddEntry(h_HMSgas_noCut, "No cuts", "l");
    l_HMSgas->AddEntry(h_HMSgas_withCut, "With cuts", "l");
    l_HMSgas->Draw();
    h_HMSgas_noCut->Write();
    h_HMSgas_withCut->Write();
    c_HMSgas->Print(Form("%s/c_HMSgas.root", pathOut.Data()), "root");
    c_HMSgas->Print(Form("%s/c_HMSgas.pdf", pathOut.Data()), "pdf");

    //---HmsCal
    auto h_HMScal_noCut = new TH1F("h_HMScal_noCut", "; H.cal.etottracknorm; Counts", 500, 0, 3);
    auto h_HMScal_withCut = new TH1F("h_HMScal_withCut", "; H.cal.etottracknorm; Counts", 500, 0, 3);
    ch->Project("h_HMScal_noCut", "H.cal.etottracknorm");
    ch->Project("h_HMScal_withCut", "H.cal.etottracknorm", "P.hgcer.npeSum > 0.7 && H.cer.npeSum > 4.5 && H.cer.npeSum < 19.5 && P.cal.etottracknorm < 1.0 && P.ngcer.npeSum < 2.8 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77");
    auto c_HMScal = new TCanvas("c_HMScal", "HMS Cal", 600, 400);
    c_HMScal->cd();
    h_HMScal_noCut->SetLineColor(kBlack);
    h_HMScal_noCut->SetLineStyle(2);
    h_HMScal_noCut->SetLineWidth(2);
    h_HMScal_withCut->SetLineColor(kRed); // Red for with cuts
    h_HMScal_withCut->SetLineWidth(2);
    h_HMScal_noCut->Draw("HIST");
    h_HMScal_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_HMScal = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_HMScal->SetTextSize(0.03);
    l_HMScal->SetBorderSize(0);
    l_HMScal->AddEntry(h_HMScal_noCut, "No cuts", "l");
    l_HMScal->AddEntry(h_HMScal_withCut, "With cuts", "l");
    l_HMScal->Draw();
    h_HMScal_noCut->Write();
    h_HMScal_withCut->Write();
    c_HMScal->Print(Form("%s/c_HMScal.root", pathOut.Data()), "root");
    c_HMScal->Print(Form("%s/c_HMScal.pdf", pathOut.Data()), "pdf");

    //---SHmsCal
    auto h_SHMScal = new TH1F("h_SHMScal", "; P.cal.etottracknorm; Counts", 500, 0, 20);
    ch->Project("h_SHMScal", "P.cal.etottracknorm", "H.cal.etottracknorm > 0.8 && H.cal.etottracknorm < 1.2 && H.cer.npeSum > 7");
    auto c_SHMScal = new TCanvas("c_SHMScal", "c_SHMScal", 600, 400);
    c_SHMScal->cd();
    h_SHMScal->SetMinimum(0.0);
    h_SHMScal->SetLineColor(kRed);
    h_SHMScal->Draw();
    auto l_SHMScal = new TLegend(0.25, 0.75, 0.45, 0.86);
    l_SHMScal->SetTextSize(0.02);
    l_SHMScal->SetBorderSize(0);
    l_SHMScal->AddEntry(h_SHMScal, "no cut", "l");
    l_SHMScal->Draw();
    h_SHMScal->Write();
    c_SHMScal->Print(Form("%s/c_SHMScal.root", pathOut.Data()),"root");
    c_SHMScal->Print(Form("%s/c_SHMScal.pdf", pathOut.Data()),"pdf"); 

    //SHMS NGC 
    auto h_SHMSngc_noCut = new TH1F("h_SHMSngc_noCut", "; P.ngcer.npeSum; Counts", 500, 0, 50);
    auto h_SHMSngc_withCut = new TH1F("h_SHMSngc_withCut", "; P.ngcer.npeSum; Counts", 500, 0, 50);
    ch->Project("h_SHMSngc_noCut", "P.ngcer.npeSum");
    ch->Project("h_SHMSngc_withCut", "P.ngcer.npeSum", "P.hgcer.npeSum > 0.7 && H.cal.etottracknorm > 0.9 && H.cal.etottracknorm < 1.12 && H.cer.npeSum > 4.5 && H.cer.npeSum < 19.5 && P.cal.etottracknorm < 1.0 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77");
    auto c_SHMSngc = new TCanvas("c_SHMSngc", "SHMS NGC", 600, 400);
    c_SHMSngc->cd();
    h_SHMSngc_noCut->SetLineColor(kBlack);
    h_SHMSngc_noCut->SetLineStyle(2);
    h_SHMSngc_noCut->SetLineWidth(2);
    h_SHMSngc_withCut->SetLineColor(kRed); // Red for with cuts
    h_SHMSngc_withCut->SetLineWidth(2);
    h_SHMSngc_noCut->Draw("HIST");
    h_SHMSngc_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_SHMSngc = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_SHMSngc->SetTextSize(0.03);
    l_SHMSngc->SetBorderSize(0);
    l_SHMSngc->AddEntry(h_SHMSngc_noCut, "No cuts", "l");
    l_SHMSngc->AddEntry(h_SHMSngc_withCut, "With cuts", "l");
    l_SHMSngc->Draw();
    h_SHMSngc_noCut->Write();
    h_SHMSngc_withCut->Write();
    c_SHMSngc->Print(Form("%s/c_SHMSngc.root", pathOut.Data()), "root");
    c_SHMSngc->Print(Form("%s/c_SHMSngc.pdf", pathOut.Data()), "pdf");

    //----SHMS HGC
    auto h_SHMShgc_noCut = new TH1F("h_SHMShgc_noCut", "; P.hgcer.npeSum; Counts", 500, 0, 50);
    auto h_SHMShgc_withCut = new TH1F("h_SHMShgc_withCut", "; P.gcer.npeSum; Counts", 500, 0, 50);
    ch->Project("h_SHMShgc_noCut", "P.hgcer.npeSum");
    ch->Project("h_SHMShgc_withCut", "P.hgcer.npeSum", "H.cal.etottracknorm > 0.9 && H.cal.etottracknorm < 1.12 && H.cer.npeSum > 4.5 && H.cer.npeSum < 19.5 && P.cal.etottracknorm < 1.0 && P.ngcer.npeSum < 2.8 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77");
    auto c_SHMShgc = new TCanvas("c_SHMShgc", "SHMS HGC", 600, 400);
    c_SHMShgc->cd();
    h_SHMShgc_noCut->SetLineColor(kBlack);
    h_SHMShgc_noCut->SetLineStyle(2);
    h_SHMShgc_noCut->SetLineWidth(2);
    h_SHMShgc_withCut->SetLineColor(kRed); // Red for with cuts
    h_SHMShgc_withCut->SetLineWidth(2);
    h_SHMShgc_noCut->Draw("HIST");
    h_SHMShgc_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_SHMShgc = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_SHMShgc->SetTextSize(0.03);
    l_SHMShgc->SetBorderSize(0);
    l_SHMShgc->AddEntry(h_SHMShgc_noCut, "No cuts", "l");
    l_SHMShgc->AddEntry(h_SHMShgc_withCut, "With cuts", "l");
    l_SHMShgc->Draw();
    h_SHMShgc_noCut->Write();
    h_SHMShgc_withCut->Write();
    c_SHMShgc->Print(Form("%s/c_SHMShgc.root", pathOut.Data()), "root");
    c_SHMShgc->Print(Form("%s/c_SHMShgc.pdf", pathOut.Data()), "pdf");

    //----aero
    auto h_aero_noCut = new TH1F("h_aero_noCut", "; P.aero.npeSum; Counts", 500, 0, 50);
    auto h_aero_withCut = new TH1F("h_aero_withCut", "; P.aero.npeSum; Counts", 500, 0, 50);
    ch->Project("h_aero_noCut", "P.aero.npeSum");
    ch->Project("h_aero_withCut", "P.aero.npeSum", "P.hgcer.npeSum > 0.7 && H.cal.etottracknorm > 0.9 && H.cal.etottracknorm < 1.12 && H.cer.npeSum > 4.5 && H.cer.npeSum < 19.5 && P.cal.etottracknorm < 1.0 && P.ngcer.npeSum < 2.8 && RFTime.SHMS_RFtimeDist > 1.6 && RFTime.SHMS_RFtimeDist < 2.77");
    auto c_aero = new TCanvas("c_aero", "SHMS Aero", 600, 400);
    c_aero->cd();
    h_aero_noCut->SetLineColor(kBlack);
    h_aero_noCut->SetLineStyle(2);
    h_aero_noCut->SetLineWidth(2);
    h_aero_withCut->SetLineColor(kRed); // Red for with cuts
    h_aero_withCut->SetLineWidth(2);
    h_aero_noCut->Draw("HIST");
    h_aero_withCut->Draw("HIST SAME");  // Overlay with-cut histogram
    auto l_aero = new TLegend(0.6, 0.7, 0.9, 0.85); // Position the legend
    l_aero->SetTextSize(0.03);
    l_aero->SetBorderSize(0);
    l_aero->AddEntry(h_aero_noCut, "No cuts", "l");
    l_aero->AddEntry(h_aero_withCut, "With cuts", "l");
    l_aero->Draw();
    h_aero_noCut->Write();
    h_aero_withCut->Write();
    c_aero->Print(Form("%s/c_aero.root", pathOut.Data()), "root");
    c_aero->Print(Form("%s/c_aero.pdf", pathOut.Data()), "pdf");

    //---MMpi vs aerogel no cut
    auto h_MMpiVsAeronc = new TH2D("h_MMpiVsAeronc", ";P.kin.secondary.MMpi; P.aero.npeSum", 150, 0.2, 2.0, 150, 0.2, 35);
    ch->Project("h_MMpiVsAeronc", "P.aero.npeSum: P.kin.secondary.MMpi");
    auto c_MMpiVsAeronc = new TCanvas("c_MMpiVsAeronc", "MMpi Vs SHMS Aerogel", 600, 400);
    c_MMpiVsAeronc->cd();
    c_MMpiVsAeronc->Clear();
    c_MMpiVsAeronc->SetLogz();
    h_MMpiVsAeronc->Draw("colz");
    h_MMpiVsAeronc->Write();
    c_MMpiVsAeronc->Print(Form("%s/c_MMpiVsAero_nocut.root", pathOut.Data()), "root");
    c_MMpiVsAeronc->Print(Form("%s/c_MMpiVsAero_nocut.pdf", pathOut.Data()), "pdf");


    //----MMpi vs aerogel cut
   auto h_MMpiVsAero = new TH2D("h_MMpiVsAero", ";P.kin.secondary.MMpi; P.aero.npeSum", 150, 0.2, 2.0, 150, 0.2, 35);
   ch->Project("h_MMpiVsAero", "P.aero.npeSum: P.kin.secondary.MMpi", (pcal + "&&"  + rf + "&&" + ct + "&&" + ngc + "&&" + hcal + "&&" + hcer).Data());//
   auto c_MMpiVsAero = new TCanvas("c_MMpiVsAero", "MMpi Vs SHMS Aerogel", 600, 400);
   c_MMpiVsAero->cd();
   c_MMpiVsAero->Clear();
   c_MMpiVsAero->SetLogz();
   h_MMpiVsAero->Draw("colz");
   h_MMpiVsAero->Write();
   c_MMpiVsAero->Print(Form("%s/c_MMpiVsAero.root", pathOut.Data()), "root");
   c_MMpiVsAero->Print(Form("%s/c_MMpiVsAero.pdf", pathOut.Data()), "pdf");

   //---MMpi vs HGC no cut
   auto h_MMpiVsHGCn = new TH2D("h_MMpiVsHGCn", ";P.kin.secondary.MMpi; P.hgcer.npeSum", 150, 0.3, 2.0, 150, 0.2, 30);
   ch->Project("h_MMpiVsHGCn", "P.hgcer.npeSum: P.kin.secondary.MMpi");
   auto c_MMpiVsHGCn = new TCanvas("c_MMpiVsHGCn", "MMpi Vs SHMS Heavy Gas", 600, 400);
   c_MMpiVsHGCn->cd();
   c_MMpiVsHGCn->SetLogz();
   h_MMpiVsHGCn->Draw("colz");
   h_MMpiVsHGCn->Write();
   c_MMpiVsHGCn->Print(Form("%s/c_MMpiVsHGC_nocut.root", pathOut.Data()), "root");
   c_MMpiVsHGCn->Print(Form("%s/c_MMpiVsHGC_nocut.pdf", pathOut.Data()), "pdf");


   //----MMpi vs HGC
   auto h_MMpiVsHGC = new TH2D("h_MMpiVsHGC", ";P.kin.secondary.MMpi; P.hgcer.npeSum", 150, 0.3, 2.0, 150, 0.2, 30);
   ch->Project("h_MMpiVsHGC", "P.hgcer.npeSum: P.kin.secondary.MMpi", (pcal + "&&"  + rf + "&&" + ct+"&&" + ngc + "&&" + hcal + "&&" + hcer).Data());//
   auto c_MMpiVsHGC = new TCanvas("c_MMpiVsHGC", "MMpi Vs SHMS Heavy Gas", 600, 400);
   c_MMpiVsHGC->cd();
   c_MMpiVsHGC->SetLogz();
   h_MMpiVsHGC->Draw("colz");
   h_MMpiVsHGC->Write();
   c_MMpiVsHGC->Print(Form("%s/c_MMpiVsHGC.root", pathOut.Data()), "root");
   c_MMpiVsHGC->Print(Form("%s/c_MMpiVsHGC.pdf", pathOut.Data()), "pdf");

   //---MMpi vs P.cal.etottracknorm no cut
   auto h_MMpiVsPcaln = new TH2D("h_MMpiVsPcaln", ";P.kin.secondary.MMpi; P.cal.etottracknorm", 100, 0.3, 2.0, 100, 0.0, 3.0);
   ch->Project("h_MMpiVsPcaln", "P.cal.etottracknorm: P.kin.secondary.MMpi");
   auto c_MMpiVsPcaln = new TCanvas("c_MMpiVsPcaln", "MMpi VS SHMS Cal", 600, 400);
   c_MMpiVsPcaln->cd();
   c_MMpiVsPcaln->SetLogz();
   h_MMpiVsPcaln->Draw("colz");
   h_MMpiVsPcaln->Write();
   c_MMpiVsPcaln->Print(Form("%s/c_MMpiVsPcal_nocut.root", pathOut.Data()), "root");
   c_MMpiVsPcaln->Print(Form("%s/c_MMpiVsPcal_nocut.pdf", pathOut.Data()), "pdf");

   //---MMpi vs P.cal.etottracknorm
   auto h_MMpiVsPcal = new TH2D("h_MMpiVsPcal", ";P.kin.secondary.MMpi; P.cal.etottracknorm", 100, 0.3, 2.0, 100, 0.0, 3.0);
   ch->Project("h_MMpiVsPcal", "P.cal.etottracknorm: P.kin.secondary.MMpi", (rf + "&&" + ct+"&&" + ngc + "&&" + hcal + "&&" + hcer).Data());
   auto c_MMpiVsPcal = new TCanvas("c_MMpiVsPcal", "MMpi VS SHMS Cal", 600, 400);
   c_MMpiVsPcal->cd();
   c_MMpiVsPcal->SetLogz();
   h_MMpiVsPcal->Draw("colz");
   h_MMpiVsPcal->Write();
   c_MMpiVsPcal->Print(Form("%s/c_MMpiVsPcal.root", pathOut.Data()), "root");
   c_MMpiVsPcal->Print(Form("%s/c_MMpiVsPcal.pdf", pathOut.Data()), "pdf");

   //---MMpi vs Hcal no cut
   auto h_MMpiVsHcaln = new TH2D("h_MMpiVsHcaln", ";P.kin.secondary.MMpi; H.cal.etottracknorm", 150, 0.3, 2, 150, 0.4, 1.6);
   ch->Project("h_MMpiVsHcaln", "H.cal.etottracknorm: P.kin.secondary.MMpi");
   auto c_MMpiVsHcaln = new TCanvas("c_MMpiVsHcaln", "MMpi Vs HMS Cal", 600, 400);
   c_MMpiVsHcaln->cd();
   c_MMpiVsHcaln->SetLogz();
   h_MMpiVsHcaln->Draw("colz");
   h_MMpiVsHcaln->Write();
   c_MMpiVsHcaln->Print(Form("%s/c_MMpiVsHcal_nocut.root", pathOut.Data()), "root");
   c_MMpiVsHcaln->Print(Form("%s/c_MMpiVsHcal_nocut.pdf", pathOut.Data()), "pdf");

   //---MMpi vs Hcal
   auto h_MMpiVsHcal = new TH2D("h_MMpiVsHcal", ";P.kin.secondary.MMpi; H.cal.etottracknorm", 150, 0.3, 2, 150, 0.4, 1.6);
   ch->Project("h_MMpiVsHcal", "H.cal.etottracknorm: P.kin.secondary.MMpi", (pcal + "&&"  + rf + "&&" + ct+"&&" + ngc + "&&" + hcer).Data());
   auto c_MMpiVsHcal = new TCanvas("c_MMpiVsHcal", "MMpi Vs HMS Cal", 600, 400);
   c_MMpiVsHcal->cd();
   c_MMpiVsHcal->SetLogz();
   h_MMpiVsHcal->Draw("colz");
   h_MMpiVsHcal->Write();
   c_MMpiVsHcal->Print(Form("%s/c_MMpiVsHcal.root", pathOut.Data()), "root");
   c_MMpiVsHcal->Print(Form("%s/c_MMpiVsHcal.pdf", pathOut.Data()), "pdf");

   //----MMpi vs NGC no cut
   auto h_MMpiVsNgcn = new TH2D("h_MMpiVsNgcn", ";P.kin.secondary.MMpi; P.ngcer.npeSum", 120, 0.3, 2.0, 120, 0.1, 35);
   ch->Project("h_MMpiVsNgcn", "P.ngcer.npeSum: P.kin.secondary.MMpi");
   auto c_MMpiVsNgcn = new TCanvas("c_MMpiVsNgcn", "MMpi Vs SHMS Nobel Gas", 600, 400);
   c_MMpiVsNgcn->cd();
   c_MMpiVsNgcn->SetLogz();
   h_MMpiVsNgcn->Draw("colz");
   h_MMpiVsNgcn->Write();
   c_MMpiVsNgcn->Print(Form("%s/c_MMpiVsNgc_nocut.root", pathOut.Data()), "root");
   c_MMpiVsNgcn->Print(Form("%s/c_MMpiVsNgc_nocut.pdf", pathOut.Data()), "pdf");
   //----MMpi vs NGC
   auto h_MMpiVsNgc = new TH2D("h_MMpiVsNgc", ";P.kin.secondary.MMpi; P.ngcer.npeSum", 120, 0.3, 2.0, 120, 0.1, 18);
   ch->Project("h_MMpiVsNgc", "P.ngcer.npeSum: P.kin.secondary.MMpi", (pcal + "&&"  + rf + "&&" + ct+"&&" + hcal + "&&" + hcer).Data());
   auto c_MMpiVsNgc = new TCanvas("c_MMpiVsNgc", "MMpi Vs SHMS Nobel Gas", 600, 400);
   c_MMpiVsNgc->cd();
   c_MMpiVsNgc->SetLogz();
   h_MMpiVsNgc->Draw("colz");
   h_MMpiVsNgc->Write();
   c_MMpiVsNgc->Print(Form("%s/c_MMpiVsNgc.root", pathOut.Data()), "root");
   c_MMpiVsNgc->Print(Form("%s/c_MMpiVsNgc.pdf", pathOut.Data()), "pdf");

   //----NGCER vs HGC
   auto h_NgcVsHgc = new TH2D("h_NgcVsHgc", ";P.ngcer.npeSum; P.hgcer.npeSum", 200, 0.0, 12, 200, 0.3, 21);
   ch->Project("h_NgcVsHgc", "P.hgcer.npeSum: P.ngcer.npeSum");
   auto c_NgcVsHgc = new TCanvas("c_NgcVsHgc", "SHMS Nobel Gas VS SHMS Heavy Gas", 600, 400);
   c_NgcVsHgc->cd();
   c_NgcVsHgc->SetLogz();
   h_NgcVsHgc->Draw("colz");
   h_NgcVsHgc->Write();
   c_NgcVsHgc->Print(Form("%s/c_NgcVsHgc.root", pathOut.Data()), "root");
   c_NgcVsHgc->Print(Form("%s/c_NgcVsHgc.pdf", pathOut.Data()), "pdf");
   

   //----Aero vs NGC
   auto h_NgcVsAero = new TH2D("h_NgcVsAero", ";P.ngcer.npeSum; P.aero.npeSum", 200, 0.0, 12, 200, 0, 27);
   ch->Project("h_NgcVsAero", "P.aero.npeSum: P.ngcer.npeSum");
   auto c_NgcVsAero = new TCanvas("c_NgcVsAero", "SHMS Nobel Gas VS SHMS Aerogel", 600, 400);
   c_NgcVsAero->cd();
   c_NgcVsAero->SetLogz();
   h_NgcVsAero->Draw("colz");
   h_NgcVsAero->Write();
   c_NgcVsAero->Print(Form("%s/c_NgcVsAero.root", pathOut.Data()), "root");
   c_NgcVsAero->Print(Form("%s/c_NgcVsAero.pdf", pathOut.Data()), "pdf");

    //---aerogel vs HGC no cut
   auto h_AeroVsHgcn = new TH2D("h_AeroVsHgcn", ";P.aero.npeSum; P.hgcer.npeSum", 150, 0.2, 24, 150, 0.2, 24);
   ch->Project("h_AeroVsHgcn", "P.hgcer.npeSum: P.aero.npeSum");
   auto c_AeroVsHgcn = new TCanvas("c_AeroVsHgcn", "SHMS Aerogel VS SHMS Heavy Gas", 600, 400);
   c_AeroVsHgcn->cd();
   c_AeroVsHgcn->SetLogz();
   h_AeroVsHgcn->Draw("colz");
   h_AeroVsHgcn->Write();
   c_AeroVsHgcn->Print(Form("%s/c_AeroVsHgc_nocut.root", pathOut.Data()), "root");
   c_AeroVsHgcn->Print(Form("%s/c_AeroVsHgc_nocut.pdf", pathOut.Data()), "pdf");
    

   //---aerogel vs HGC
   auto h_AeroVsHgc = new TH2D("h_AeroVsHgc", ";P.aero.npeSum; P.hgcer.npeSum", 150, 0.2, 18, 150, 0.2, 24);
   ch->Project("h_AeroVsHgc", "P.hgcer.npeSum: P.aero.npeSum", (pcal + "&&"  + rf + "&&" + ct + "&&" + ngc + "&&" + hcal + "&&" + hcer).Data());
   auto c_AeroVsHgc = new TCanvas("c_AeroVsHgc", "SHMS Aerogel VS SHMS Heavy Gas", 600, 400);
   c_AeroVsHgc->cd();
   c_AeroVsHgc->SetLogz();
   h_AeroVsHgc->Draw("colz");
   h_AeroVsHgc->Write();
   c_AeroVsHgc->Print(Form("%s/c_AeroVsHgc.root", pathOut.Data()), "root");
   c_AeroVsHgc->Print(Form("%s/c_AeroVsHgc.pdf", pathOut.Data()), "pdf");


   //----HGC vs SHMS cal
   auto h_HgcVsPcal = new TH2D("h_HgcVsPcal", ";P.hgcer.npeSum; P.cal.etottracknorm", 300, 0.0, 12, 300, 0.0, 6);
   ch->Project("h_HgcVsPcal", "P.cal.etottracknorm;:P.hgcer.npeSum");
   auto c_HgcVsPcal = new TCanvas("c_HgcVsPcal", "SHMS Heavy Gas VS SHMS cal", 600, 400);
   c_HgcVsPcal->cd();
   c_HgcVsPcal->SetLogz();
   h_HgcVsPcal->Draw("colz");
   h_HgcVsPcal->Write();
   c_HgcVsPcal->Print(Form("%s/c_HgcVsPcal.root", pathOut.Data()), "root");
   c_HgcVsPcal->Print(Form("%s/c_HgcVsPcal.pdf", pathOut.Data()), "pdf");

   //----aero vs SHMS cal nocut
   auto h_AeroVsPcal_nocut = new TH2D("h_AeroVsPcal_nocut", ";P.aero.npeSum; P.cal.etottracknorm;", 300, 0.0, 13, 300, 0.0, 6.0);
   ch->Project("h_AeroVsPcal_nocut", "P.cal.etottracknorm;:P.aero.npeSum");
   auto c_AeroVsPcal_nocut = new TCanvas("c_AeroVsPcal_nocut", "SHMS Aerogel VS SHMS Cal", 600, 400);
   c_AeroVsPcal_nocut->cd();
   c_AeroVsPcal_nocut->SetLogz();
   h_AeroVsPcal_nocut->Draw("colz");
   h_AeroVsPcal_nocut->Write();
   c_AeroVsPcal_nocut->Print(Form("%s/c_AeroVsPcal_nocut.root", pathOut.Data()), "root");
   c_AeroVsPcal_nocut->Print(Form("%s/c_AeroVsPcal_nocut.pdf", pathOut.Data()), "pdf");

   //----aero vs SHMS cal
   auto h_AeroVsPcal = new TH2D("h_AeroVsPcal", ";P.aero.npeSum; P.cal.etottracknorm;", 300, 0.0, 13, 300, 0.0, 6.0);
   ch->Project("h_AeroVsPcal", "P.cal.etottracknorm;:P.aero.npeSum");
   auto c_AeroVsPcal = new TCanvas("c_AeroVsPcal", "SHMS Aerogel VS SHMS Cal", 600, 400);
   c_AeroVsPcal->cd();
   c_AeroVsPcal->SetLogz();
   h_AeroVsPcal->Draw("colz");
   h_AeroVsPcal->Write();
   c_AeroVsPcal->Print(Form("%s/c_AeroVsPcal.root", pathOut.Data()), "root");
   c_AeroVsPcal->Print(Form("%s/c_AeroVsPcal.pdf", pathOut.Data()), "pdf");

    //----NGC vs SHMS cal nocut
    auto h_NgcVsPcal_nocut = new TH2D("h_NgcVsPcal_nocut", ";P.ngcer.npeSum; P.cal.etottracknorm", 300, 0, 12, 300, 0, 6);
    ch->Project("h_NgcVsPcal_nocut", "P.cal.etottracknorm: P.ngcer.npeSum");
    auto c_NgcVsPcal_nocut = new TCanvas("c_NgcVsPcal_nocut", "SHMS Nobel Gas VS SHMS Cal", 600, 400);
    c_NgcVsPcal_nocut->cd();
    c_NgcVsPcal_nocut->SetLogz();
    h_NgcVsPcal_nocut->Draw("colz");
    h_NgcVsPcal_nocut->Write();
    c_NgcVsPcal_nocut->Print(Form("%s/c_NgcVsPcal_nocut.root", pathOut.Data()), "root");
    c_NgcVsPcal_nocut->Print(Form("%s/c_NgcVsPcal_nocut.pdf", pathOut.Data()), "pdf");

   //----NGC vs SHMS cal
   auto h_NgcVsPcal = new TH2D("h_NgcVsPcal", ";P.ngcer.npeSum; P.cal.etottracknorm", 300, 0, 12, 300, 0, 6);
   ch->Project("h_NgcVsPcal", "P.cal.etottracknorm: P.ngcer.npeSum", (rf + "&&" + ct+"&&" + hcal + "&&" + hcer).Data());
   auto c_NgcVsPcal = new TCanvas("c_NgcVsPcal", "SHMS Nobel Gas VS SHMS Cal", 600, 400);
   c_NgcVsPcal->cd();
   c_NgcVsPcal->SetLogz();
   h_NgcVsPcal->Draw("colz");
   h_NgcVsPcal->Write();
   c_NgcVsPcal->Print(Form("%s/c_NgcVsPcal.root", pathOut.Data()), "root");
   c_NgcVsPcal->Print(Form("%s/c_NgcVsPcal.pdf", pathOut.Data()), "pdf");
   
   //----SHMS cal vs HMS cal
   auto h_PcalVsHcal = new TH2D("h_PcalVsHcal", ";P.cal.etottracknorm; H.cal.etottracknorm;", 300, 0.0, 6.0, 300, 0.4, 1.6);
   ch->Project("h_PcalVsHcal", "H.cal.etottracknorm:P.cal.etottracknorm");
   auto c_PcalVsHcal = new TCanvas("c_HGCVsPcal", "SHMS cal vs HMS cal", 600, 400);
   c_PcalVsHcal->cd();
   c_PcalVsHcal->SetLogz();
   h_PcalVsHcal->Draw("colz");
   h_PcalVsHcal->Write();
   c_PcalVsHcal->Print(Form("%s/c_PcalVsHcal.root", pathOut.Data()), "root");
   c_PcalVsHcal->Print(Form("%s/c_PcalVsHcal.pdf", pathOut.Data()), "pdf");

    //---MMpi vs HMS heavy gas no cut
   auto h_MMpiVsHcern = new TH2D("h_MMpiVsHcern", ";P.kin.secondary.MMpi; H.cer.npeSum", 100, 0.3, 2.0, 100, 0.1, 30);
   ch->Project("h_MMpiVsHcern", "H.cer.npeSum: P.kin.secondary.MMpi");
   auto c_MMpiVsHcern = new TCanvas("c_MMpiVsHcern", "MMpi Vs HMS Cer", 600, 400);
   c_MMpiVsHcern->cd();
   c_MMpiVsHcern->SetLogz();
   h_MMpiVsHcern->Draw("colz");
   h_MMpiVsHcern->Write();
   c_MMpiVsHcern->Print(Form("%s/c_MMpiVsHcer_nocut.root", pathOut.Data()), "root");
   c_MMpiVsHcern->Print(Form("%s/c_MMpiVsHcer_nocut.pdf", pathOut.Data()), "pdf");
   
   //---MMpi vs HMS heavy gas
   auto h_MMpiVsHcer = new TH2D("h_MMpiVsHcer", ";P.kin.secondary.MMpi; H.cer.npeSum", 100, 0.3, 2.0, 100, 0.1, 30);
   ch->Project("h_MMpiVsHcer", "H.cer.npeSum: P.kin.secondary.MMpi", (pcal + "&&"  + rf + "&&" + ct+"&&" + ngc + "&&" + hcal).Data());
   auto c_MMpiVsHcer = new TCanvas("c_MMpiVsHcer", "MMpi Vs HMS Cer", 600, 400);
   c_MMpiVsHcer->cd();
   c_MMpiVsHcer->SetLogz();
   h_MMpiVsHcer->Draw("colz");
   h_MMpiVsHcer->Write();
   c_MMpiVsHcer->Print(Form("%s/c_MMpiVsHcer.root", pathOut.Data()), "root");
   c_MMpiVsHcer->Print(Form("%s/c_MMpiVsHcer.pdf", pathOut.Data()), "pdf");

   //----MMpi vs rftime no cut
   auto h_MMpiVsrfnc = new TH2D("h_MMpiVsrfnc", ";P.kin.secondary.MMpi; RFTime.SHMS_RFtimeDist", 150, 0.3, 2.0, 150, 0, 4.0);
   ch->Project("h_MMpiVsrfnc", "RFTime.SHMS_RFtimeDist: P.kin.secondary.MMpi");
   auto c_MMpiVsrfnc = new TCanvas("c_MMpiVsrfnc", "c_MMpiVsrf", 600, 400);
   c_MMpiVsrfnc->cd();
   c_MMpiVsrfnc->SetLogz();
   h_MMpiVsrfnc->Draw("colz");
   h_MMpiVsrfnc->Write();
   c_MMpiVsrfnc->Print(Form("%s/c_MMpiVsrf_nocut.root", pathOut.Data()), "root");
   c_MMpiVsrfnc->Print(Form("%s/c_MMpiVsrf_nocut.pdf", pathOut.Data()), "pdf");

   //----MMpi Vs RFtime cut 
   auto h_MMpiVsrf = new TH2D("h_MMpiVsrf", ";P.kin.secondary.MMpi; RFTime.SHMS_RFtimeDist", 150, 0.3, 2.0, 150, 0, 4.0);
   ch->Project("h_MMpiVsrf", "RFTime.SHMS_RFtimeDist: P.kin.secondary.MMpi", (pcal + "&&" + ct+"&&" + ngc + "&&" + hcal + "&&" + hcer).Data());
   auto c_MMpiVsrf = new TCanvas("c_MMpiVsrf", "c_MMpiVsrf", 600, 400);
   c_MMpiVsrf->cd();
   c_MMpiVsrf->SetLogz();
   h_MMpiVsrf->Draw("colz");
   h_MMpiVsrf->Write();
   c_MMpiVsrf->Print(Form("%s/c_MMpiVsrf.root", pathOut.Data()), "root");
   c_MMpiVsrf->Print(Form("%s/c_MMpiVsrf.pdf", pathOut.Data()), "pdf");

   //-----epi-Cointime vs Aero
   auto h_ePiCoinTimeVsAero = new TH2D("h_ePiCoinTimeVsAero", ";P.aero.npeSum; CTime.ePiCoinTime_ROC1", 300, 0.0, 23, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsAero", "CTime.ePiCoinTime_ROC1 - 62.8: P.aero.npeSum");
   auto c_ePiCoinTimeVsAero = new TCanvas("c_ePiCoinTimeVsAero", "Electron-Pion CoinTime VS SHMS Aerogel", 600, 400);
   c_ePiCoinTimeVsAero->cd();
   c_ePiCoinTimeVsAero->SetLogz();
   h_ePiCoinTimeVsAero->Draw("colz");
   h_ePiCoinTimeVsAero->Write();
   c_ePiCoinTimeVsAero->Print(Form("%s/c_ePiCoinTimeVsAero.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsAero->Print(Form("%s/c_ePiCoinTimeVsAero.pdf", pathOut.Data()),"pdf");
   //------epi-Cointime vs HGC
   auto h_ePiCoinTimeVsHgc = new TH2D("h_ePiCoinTimeVsHgc", ";P.hgcer.npeSum; CTime.ePiCoinTime_ROC1", 300, 0.0, 21, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsHgc", "CTime.ePiCoinTime_ROC1 - 63.2: P.hgcer.npeSum");
   auto c_ePiCoinTimeVsHgc = new TCanvas("c_ePiCoinTimeVsHgc", "Electron-Pion CoinTime VS SHMS Heavy Gas", 600, 400);
   c_ePiCoinTimeVsHgc->cd();
   c_ePiCoinTimeVsHgc->SetLogz();
   h_ePiCoinTimeVsHgc->Draw("colz");
   h_ePiCoinTimeVsHgc->Write();
   c_ePiCoinTimeVsHgc->Print(Form("%s/c_ePiCoinTimeVsHgc.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsHgc->Print(Form("%s/c_ePiCoinTimeVsHgc.pdf", pathOut.Data()),"pdf");  
   //----epi-Cointime vs NGC
   auto h_ePiCoinTimeVsNgc = new TH2D("h_ePiCoinTimeVsNgc", ";P.ngcer.npeSum; CTime.ePiCoinTime_ROC1", 300, 0, 10, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsNgc", "CTime.ePiCoinTime_ROC1-62.8: P.ngcer.npeSum");
   auto c_ePiCoinTimeVsNgc = new TCanvas("c_ePiCoinTimeVsNgc", "Electron-Pion CoinTime VS SHMS Nobel Gas", 600, 400);
   c_ePiCoinTimeVsNgc->cd();
   c_ePiCoinTimeVsNgc->SetLogz();
   h_ePiCoinTimeVsNgc->Draw("colz");
   h_ePiCoinTimeVsNgc->Write();
   c_ePiCoinTimeVsNgc->Print(Form("%s/c_ePiCoinTimeVsNgc.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsNgc->Print(Form("%s/c_ePiCoinTimeVsNgc.pdf", pathOut.Data()),"pdf"); 
   //----epi-Cointime vs Pcal
   auto h_ePiCoinTimeVsPcal = new TH2D("h_ePiCoinTimeVsPcal", ";P.cal.etottracknorm; CTime.ePiCoinTime_ROC1", 300, 0.0, 4.2, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsPcal", "CTime.ePiCoinTime_ROC1 - 63.2: P.cal.etottracknorm");
   auto c_ePiCoinTimeVsPcal = new TCanvas("c_ePiCoinTimeVsPcal", "Electron-Pion CoinTime VS SHMS Cal", 600, 400);
   c_ePiCoinTimeVsPcal->cd();
   c_ePiCoinTimeVsPcal->SetLogz();
   h_ePiCoinTimeVsPcal->Draw("colz");
   h_ePiCoinTimeVsPcal->Write();
   c_ePiCoinTimeVsPcal->Print(Form("%s/c_ePiCoinTimeVsPcal.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsPcal->Print(Form("%s/c_ePiCoinTimeVsPcal.pdf", pathOut.Data()),"pdf"); 
   //----epi-Cointime vs Hcal
   auto h_ePiCoinTimeVsHcal = new TH2D("h_ePiCoinTimeVsHcal", ";H.cal.etottracknorm; CTime.ePiCoinTime_ROC1", 300, 0.0, 1.5, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsHcal", "CTime.ePiCoinTime_ROC1 - 62: H.cal.etottracknorm");
   auto c_ePiCoinTimeVsHcal = new TCanvas("c_ePiCoinTimeVsHcal", "Electron-Pion CoinTime VS HMS Cal", 600, 400);
   c_ePiCoinTimeVsHcal->cd();
   c_ePiCoinTimeVsHcal->SetLogz();
   h_ePiCoinTimeVsHcal->Draw("colz");
   h_ePiCoinTimeVsHcal->Write();
   c_ePiCoinTimeVsHcal->Print(Form("%s/c_ePiCoinTimeVsHcal.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsHcal->Print(Form("%s/c_ePiCoinTimeVsHcal.pdf", pathOut.Data()),"pdf"); 
   //----epi-Cointime vs Hcer
   auto h_ePiCoinTimeVsHcer = new TH2D("h_ePiCoinTimeVsHcer", ";H.cer.npeSum; CTime.ePiCoinTime_ROC1", 300, 0.0, 30, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsHcer", "CTime.ePiCoinTime_ROC1-62.8: H.cer.npeSum");
   auto c_ePiCoinTimeVsHcer = new TCanvas("c_ePiCoinTimeVsHcer", "Electron-Pion CoinTime VS HMS Cer", 600, 400);
   c_ePiCoinTimeVsHcer->cd();
   c_ePiCoinTimeVsHcer->SetLogz();
   h_ePiCoinTimeVsHcer->Draw("colz");
   h_ePiCoinTimeVsHcer->Write();
   c_ePiCoinTimeVsHcer->Print(Form("%s/c_ePiCoinTimeVsHcer.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsHcer->Print(Form("%s/c_ePiCoinTimeVsHcer.pdf", pathOut.Data()),"pdf");
   //----epi-Cointime vs RFTime
   auto h_ePiCoinTimeVsRFtime = new TH2D("h_ePiCoinTimeVsRFtime", ";RFTime.SHMS_RFtimeDist; CTime.ePiCoinTime_ROC1", 300, 0.0, 4, 300, -20, 100);
   ch->Project("h_ePiCoinTimeVsRFtime", "CTime.ePiCoinTime_ROC1 - 62.8: RFTime.SHMS_RFtimeDist");
   auto c_ePiCoinTimeVsRFtime = new TCanvas("c_ePiCoinTimeVsRFtime", "Electron-Pion CoinTime VS HMS Cer", 600, 400);
   c_ePiCoinTimeVsRFtime->cd();
   c_ePiCoinTimeVsRFtime->SetLogz();
   h_ePiCoinTimeVsRFtime->Draw("colz");
   h_ePiCoinTimeVsRFtime->Write();
   c_ePiCoinTimeVsRFtime->Print(Form("%s/c_ePiCoinTimeVsRFtime.root", pathOut.Data()),"root");
   c_ePiCoinTimeVsRFtime->Print(Form("%s/c_ePiCoinTimeVsRFtime.pdf", pathOut.Data()),"pdf");

}
