#include "TClusterGAGGData.h"
#include "TString.h"
#include "TFile.h"
#include "TTree.h"
#include "TBranch.h"  
#include "TH1F.h"  
#include "TH2F.h"  
#include "TLegend.h"  
#include "TMath.h"  
#include "TVector3.h"  
#include "TCutG.h"  
#include "TStyle.h"  
#include "TReactionConditions.h"
#include <iostream>
#include <vector>
#include <iomanip>
#include <sstream>

void ClusterGAGG2()
{
    TString InputRootPath = "./Input/ClusterGAGG.root";
    TFile *inputFile = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)inputFile->Get("SimulatedTree");

    TClusterGAGGData *cg = nullptr;
    tree->SetBranchAddress("ClusterGAGG", &cg);

    Long64_t entries = tree->GetEntries();

    std::cout << std::left << std::setw(10) << "EventID"
          << std::setw(60) << "DeltaEGAGGHits"
          << std::setw(25) << "DeltaEGAGGTotalEnergy"
          << std::setw(65) << "ClusterGAGGHits"
          << std::setw(25) << "ClusterGAGGTotalEnergy"
          << std::setw(20) << "ClusterEnergy" << std::endl;
    
    for (Long64_t entry = 0; entry < entries; ++entry) {
        //============================================================
        //事件初始化，为了使得每一个事件开始时清零！放到for循环中可以自动初始化
        // ClusterGAGG
        std::vector<Double_t> ClusterGAGGEnergy;
        Int_t ClusterGAGGHits_Counts = 0;
        Double_t ClusterGAGGTotalEnergy = 0.;
        // DeltaEGAGG
        std::vector<Double_t> DeltaEGAGGEnergy;
        Int_t DeltaEGAGGHits_Counts = 0;
        Double_t DeltaEGAGGTotalEnergy = 0.;
        // Total Energy
        Double_t ClusterEnergy = 0.;
        //============================================================

        Long64_t EventID = entry;
        tree->GetEntry(entry);

        for(Int_t i=0;i<cg->GetClusterGAGGMultEnergy();++i){
            Double_t ClusterGAGGE = cg->GetClusterGAGGEnergy(i);
            ClusterGAGGEnergy.push_back(ClusterGAGGE);
            ClusterGAGGTotalEnergy += ClusterGAGGE;
            ++ClusterGAGGHits_Counts;
        }

        for(Int_t i=0;i<cg->GetDeltaEGAGGMultEnergy();++i)
        {
            Double_t DeltaEGAGGE = cg->GetDeltaEGAGGEnergy(i);
            DeltaEGAGGEnergy.push_back(DeltaEGAGGE);
            DeltaEGAGGTotalEnergy += DeltaEGAGGE;
            ++DeltaEGAGGHits_Counts;
        }

        ClusterEnergy = ClusterGAGGTotalEnergy + DeltaEGAGGTotalEnergy;


        // 打印输出
        if (DeltaEGAGGHits_Counts != 0 && ClusterGAGGHits_Counts != 0 && entry < 100)
        {
            std::ostringstream DeltaEInfo, ClusterInfo;

            DeltaEInfo << "DeltaEGAGGHits_Counts = " << DeltaEGAGGHits_Counts << " {";
            for (Int_t i = 0; i < DeltaEGAGGEnergy.size(); ++i)
            {
                if (i > 0) DeltaEInfo << ",";
                DeltaEInfo << DeltaEGAGGEnergy[i] << "MeV";
            }
            DeltaEInfo << "}";

            ClusterInfo << "ClusterGAGGHits_Counts = " << ClusterGAGGHits_Counts << " {";
            for (Int_t i = 0; i < ClusterGAGGEnergy.size(); ++i)
            {
                if (i > 0) ClusterInfo << ",";
                ClusterInfo << ClusterGAGGEnergy[i] << "MeV";
            }
            ClusterInfo << "}";

            std::cout << std::left << std::setw(10) << EventID
                    << std::setw(60) << DeltaEInfo.str()
                    << std::setw(25) << DeltaEGAGGTotalEnergy
                    << std::setw(65) << ClusterInfo.str()
                    << std::setw(25) << ClusterGAGGTotalEnergy
                    << std::setw(20) << ClusterEnergy << std::endl;
        }
            
        
    }

    tree->ResetBranchAddresses();
    delete cg;
    inputFile->Close();
    delete inputFile;
}





