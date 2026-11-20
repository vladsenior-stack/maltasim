#include <iostream>
#include <ROOT/RNTuple.hxx>
#include <TH3D.h>
#include <TFile.h>
#include <cmath>
#include "ROOTTHelperFunctions.h"

void EffvsParameter()
{

    gStyle->SetCanvasPreferGL(kTRUE);
    gROOT->SetStyle("ATLAS");
    //174 //112  // 70 // 181
    //std::vector<int> runNumbers= {171,172,173,174,175}; // Pix Barrel
    //std::vector<int> runNumbers = {176,177,178,179}; // Strip Barrel
    //std::vector<int> runNumbers = {180,181,182,183}; // Pix EndCap
    //std::vector<int> runNumbers = {184,185}; // Strip Endcap
    //std::vector<int> runNumbers = {186,187,188, 189, 190}; // Revised Pix Barrel 
    //std::vector<int> runNumbers = {237,237,237,237,237};
    std::vector<int> runNumbers = {284,284,284,284,284,284,284};
    //std::vector<std::string> runFiles = { "wordSpacingScan0ns", "wordSpacingScan0.5ns", "wordSpacingScan1ns","wordSpacingScan1.6ns"};
    //std::vector<std::string> labels = {"No Merging", "0.5 ns merging", "1.0 ns merging", "1.6 ns merging"};
    //std::vector<int> vcolor = {kBlack, kAzure -3, kTeal +2, kOrange +7};
    //std::vector<int> vmarkerStyle = {20, 21, 22, 23};

    //std::vector<std::string> runFiles = { "RO8ns", "RO10ns", "RO20ns", "RO100ns"};//, "RO300ns", "RO500ns", "RO1000ns"};
    //std::vector<std::string> labels = { "Veto8ns", "Veto10ns", "Veto20ns", "Veto100ns"};//, "RO300ns", "RO500ns", "RO1000ns"};

    //std::vector<std::string> runFiles = {"wordSpacingScan0ns", "RO2x8", "RO2x16", "RO2x32", "RO8x8_Full"};
    //std::vector<std::string> labels = { "No Merging", "2 #times 8   pixel group", "2 #times 16 pixel group", "2 #times 32 pixel group", "8 #times 8   pixel group"};//, "RO300ns", "RO500ns", "RO1000ns"};
    //std::vector<int> vcolor = {kBlack, kRed, kBlue, kMagenta +2, kOrange -3};
    //std::vector<int> vmarkerStyle = {20, 21, 22, 23, 47};

    //std::vector<std::string> runFiles = {"wordSpacingScan0ns", "RO2x32", "RO2x8", "RO32x2", "RO8x2"};
    //std::vector<std::string> labels = { "No Merging", "2 #times 32 pixel group", "2 #times 8   pixel group", "32 #times 2 pixel group", "8 #times 2   pixel group"};
    
    //std::vector<std::string> runFiles = {"wordSpacingScan0ns", "RO2x32", "RO4x16", "RO32x2", "RO8x8"};
    //std::vector<std::string> labels = { "No Merging", "2 #times 32 pixel group", "4 #times 16   pixel group","32 #times 2 pixel group", "8 #times 8   pixel group"};
    
    //std::vector<std::string> runFiles = {"RO2x32", "RO4x16", "RO8x8", "RO16x4", "RO32x2"};
    //std::vector<std::string> labels = {"2#times32", "4#times16", "8#times8", "16#times4", "32#times2"};


    //std::vector<std::string> runFiles = {"MERGETrack", "FIFOTrack"};
    //std::vector<std::string> labels = {"MALTA2", "MALTA3"};

    //std::vector<std::string> runFiles = {"Veto10ns", "Veto8ns", "Veto7ns", "Veto6ns"};
    //std::vector<std::string> labels = {"100MHz beam rate", "125MHz beam rate", "142MHz beam rate", "166MHz beam rate"};

    /////////// Systematic MALTA3 study Run 174

    //std::vector<std::string> runFiles = {"Nominal", "SlowDelay2ns"};
    //std::vector<std::string> labels = {"Slow Delay = 0.5ns", "Slow Delay = 2ns"};

    //std::vector<std::string> runFiles = {"busThr0.052", "Nominal", "busThr0.210"};
    //std::vector<std::string> labels = {"Bus Thr = 0.052 ns", "Bus Thr = 0.105 ns", "Bus Thr = 0.210 ns"};

    //std::vector<std::string> runFiles = {"SRAMf6.25", "SRAMf3", "Nominal", "SRAMf0.75"};
    //std::vector<std::string> labels = {"SRAM freq. = 160 MHz", "SRAM freq. = 333 MHz", "SRAM freq. 666 MHz", "SRAM freq. 1.33 GHz"};

    //std::vector<std::string> runFiles = {"Nominal_ItkLayer4", "SRAMd1"};
    //std::vector<std::string> labels = {"ITK Layer 4 Nominal", "SRAM depth = 1"};

    //std::vector<std::string> runFiles = {"Nominal"};
    //std::vector<std::string> labels = {"ITK Pix Barrel Layer 0", "ITK Pix Barrel Layer 1", "ITK Pix Barrel Layer 2", "ITK Pix Barrel Layer 3", "ITK Pix Barrel Layer 4"};
    //std::vector<std::string> labels = {"ITK Pix EndCap Ring 0", "ITK Pix EndCap Ring 1", "ITK Pix EndCap Ring 2", "ITK Pix EndCap Ring 3"};
    //std::vector<std::string> labels = {"ITK Strip EndCap Disk 0", "ITK Strip EndCap Disk 1"};

    //std::vector<std::string> runFiles = {"Nominal", "FIFOf3.125", "FIFOf1.5"};

    std::vector<std::string> runFiles = {"EIC_1bkg_proton", "EIC_2bkg_proton", "EIC_20bkg_proton", "EIC_30bkg_proton", "EIC_40bkg_proton", "EIC_50bkg_proton", "EIC_100bkg_proton"};

    //std::vector<std::string> labels = {"Pix Barrel Layer4", "Pix Barrel Layer3", "Pix Barrel Layer2", "Pix Barrel Layer1", "Pix Barrel Layer0"};
    //std::vector<double> parameters = {6.5, 3.125, 1.5};
    //std::vector<double> parameters = {20,40,60,80,100,120,140,160,180,200};
    std::vector<double> parameters = {1,2,20,30,40,50,100};
    //std::vector<std::string> labels = {"#splitline{ITK Pix Barrel}{Layer 0}", "#splitline{ITK Pix Barrel}{Layer 1}", "#splitline{ITK Pix Barrel}{Layer 2}", "#splitline{ITK Pix Barrel}{Layer 3}", "#splitline{ITK Pix Barrel}{Layer 4}"};
    std::vector<std::string> labels = {"1 bkg", "2 bkg", "20 bkg", "30 bkg", "40 bkg", "50 bkg", "100 bkg"};

    std::vector<int> vcolor = {kBlack, kMagenta +2, kRed, kAzure -3, kGreen +3};
    std::vector<int> vmarkerStyle = {20, 23, 21, 23, 21};

    //std::vector<std::string> labels = {"Perfect matching", "Real matching", "Slow matching"};

    TCanvas *c1 = new TCanvas("c1","Efficiency vs Threshold",1200,800);
    TPad *pad1 = new TPad("pad1","plot",0.0,0.0,0.75,1.0);
    TPad *pad2 = new TPad("pad2","legend",0.75,0.0,1.0,0.85);
    TPad *pad3 = new TPad("pad3","latex",0.75,0.85,1.0,1.);
    pad3->Draw();
    //c1->SetRightMargin(0.15);
    c1->SetLeftMargin(0.17);
    c1->SetTopMargin(0.09);
    //c1->SetBottomMargin(0.12);
    pad1->Draw();
    pad1->cd();
    //TLegend *leg1 = new TLegend(0.53,0.19,0.83,0.47);
    TLegend *leg1 = new TLegend(0.,0.2,1.,1.);
    //leg1->SetTextSize(0.04);
    leg1->SetTextSize(0.09);
    leg1->SetBorderSize(0);

    std::vector<TGraphErrors*> graphs;


    int colorIndex = 1; // ROOT color index (kBlue=4, kRed=2, kGreen=3, etc.)
    int globalCount = 1;
    int runCount = 0;
    std::vector<double> verrRate{};
    std::vector<double> veta{};
    double normErrRate{}, normEta{};
    /*
    std::vector<std::string> runFiles;
    for (int j=-1; j<4;j++)
    {
        for (int i = 0 ;i <10; i++)
        {
            runFiles.push_back(Form("PixBarLay%d_mu%.1f", j, (i+1)/10.0));
        }
    }
    */

    
    for (const auto &runNumber : runNumbers) 
    {
        int count = 0;
        std::vector<double> vEffAll{}, vEffErrAll{}, vThrNoErrAll{};
        int aux = 0;
        for (const std::string &tag : runFiles)
        {
            
            std::cout << tag << "; " << runNumber << std::endl;
            if(aux >= runCount *10 && aux < (runCount + 1) * 10)
            {
                // Process Simulation data
                std::vector<double> vThr, vThrErr, vThrNoErr, vEff, vEffErr, vClSize, vClSizeErr, vTiming;
                ProcessedSimulation simValues = sort_simTree_Digital(runNumber, tag);
                vThr = simValues.thr;
                vThrErr = simValues.thrErr;
                vThrNoErr = simValues.thrNoErr;
                vEff = simValues.eff;
                vEffErr = simValues.effErr;
                vClSize = simValues.clSize;
                vClSizeErr = simValues.clSizeErr;
                vTiming = simValues.timing;
                TTree* sortedSummary = simValues.tree;
                int numValidEntries = simValues.num;
                std::cout <<"numValidEntries: " << numValidEntries << std::endl;

                std::cout << "Eff: " << vEff[0] << std::endl;
                vEffAll.push_back(vEff[0]);
                vEffErrAll.push_back(vEffErr[0]);
                vThrNoErrAll.push_back(vThrNoErr[0]);
                
                std::cout << "aux count: " << aux  << "run count: " << runCount << std::endl;
            }
            aux++;

            
            

            /*
            // Get the error rate directly from the histogramed data
            std::string path = Form("Plots/local_%04d/%s/histos.root", runNumber, tag.c_str());
            std::cout << "Opening: " << path << std::endl;
            TFile* file = TFile::Open(path.c_str());
            TH2* h2Derr = (TH2*) file->Get("Thr200/h2MissMerged");
            TH2* h2All  = (TH2*) file->Get("Thr200/h2DUTHits");
            int numErrEntries = h2Derr->GetEntries();
            int numAllEntries = h2All->GetEntries();
            double errRate = (double) numErrEntries / numAllEntries;
            verrRate.push_back(errRate);
            veta.push_back(vEff[5]);
            std::cout << "veta: " << vEff[5] << std::endl;
            //std::cout << "Error Entries: " << numErrEntries << " ; All entries: " <<numAllEntries << std::endl;
            //std::cout << "Error rate: " << errRate << std::endl;
            
            if (tag == "RO8x8") 
            {
                normErrRate = errRate;
                normEta = vEff[5];
            }
            
            */
            // Graphs
        }
        TGraphErrors *gThrVSEff = new TGraphErrors(10, parameters.data(), vEffAll.data(), vThrNoErrAll.data(), vEffErrAll.data());
        graphs.push_back(gThrVSEff);
        //gThrVSEff->SetTitle(";FIFO Readout [ns];Efficiency [%]");
        gThrVSEff->SetTitle(";<#mu>;Efficiency [%]");
        gThrVSEff->SetMarkerStyle(vmarkerStyle[colorIndex -1]);
        gThrVSEff->SetMarkerSize(2.);
        gThrVSEff->SetLineWidth(3);
        gThrVSEff->SetMarkerColor(vcolor[colorIndex - 1]); //colorIndex
        gThrVSEff->SetLineColor(vcolor[colorIndex - 1]);
        gThrVSEff->GetXaxis()->SetTitleOffset(1.2);
        gThrVSEff->GetYaxis()->SetTitleOffset(1.7);
        gThrVSEff->GetXaxis()->SetLimits(10,210);
        
        
        // Draw on same canvases
        //c1->cd();    
        std::cout << colorIndex << std::endl;

        //c1->cd();
        pad1->cd();
        if (globalCount == 1) 
        {
            gThrVSEff->Draw("APL"); // first one draws axes
            gThrVSEff->SetMinimum(0);  // or some min
            gThrVSEff->SetMaximum(105.);  // or some max
            //gThrVSEff->SetMinimum(80);  // or some min
            //gThrVSEff->SetMaximum(100.1);  // or some max
        }
        else 
        {
            std::cout << "PL SAME!"<< std::endl;
            gThrVSEff->Draw("PL SAME");
            std::cout << "Passed drawing" << std::endl;
        }
        //if(count == 0) leg1->AddEntry(gThrVSEff, labels[runCount].c_str(), "lp");
        //leg1->AddEntry(gThrVSEff, labels[runCount].c_str(), "lp");
        // Increase color for next file
        colorIndex++;
        runCount++;
        globalCount++;
        count++;
    }
    for (int i = graphs.size()-1; i >= 0; --i)
    {
        leg1->AddEntry(graphs[i], labels[i].c_str(), "lp");
    }

    // Draw legends
    c1->cd(); 
    double x0 = 0.65;
    double y0 = 0.5;
    /*
    TLatex *t = new TLatex();
    t->SetTextSize(0.049);
    t->SetNDC();
    t->DrawLatex(0.25, 0.92, "#bf{MALTA3 Nominal Simulation}, 30#mum EPI");
    */
    pad2->Draw();
    pad2->cd();
    leg1->Draw();
    pad3->cd();
    TLatex *t = new TLatex();
    //t->SetTextSize(0.049);
    t->SetTextSize(0.28);
    t->SetNDC();
    t->DrawLatex(0., 0.2, "#splitline{#bf{MALTA3 Simulation}}{        30#mum EPI}");


    pad1->SetLeftMargin(0.17);
    pad1->SetRightMargin(0.02);

    pad2->SetLeftMargin(0.0);
    pad2->SetRightMargin(0.0);
    
    c1->SaveAs("PublicPlots/EffThr_GroupParityV2.pdf");
    c1->SaveAs("PublicPlots/EffThr_GroupParityV2.C");

}