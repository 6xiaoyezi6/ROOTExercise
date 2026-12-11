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

void ClusterGAGG()
{
    TString InputRootPath = "./Input/ClusterGAGG.root";
    TFile *inputFile = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)inputFile->Get("SimulatedTree");

    TClusterGAGGData *cg = nullptr;
    tree->SetBranchAddress("ClusterGAGG", &cg);

    //这四个量也可以放到for循环中进行初始化，参考ClusterGAGG2.C
    Double_t EventID =0;
    std::vector<Double_t> ClusterGAGGEnergy;
    std::vector<Double_t> DeltaEGAGGEnergy;
    Double_t ClusterEnergy;


    Long64_t entries = tree->GetEntries();
    for (Long64_t entry = 0; entry < entries; ++entry) {
        tree->GetEntry(entry);
        EventID = entry;

        //事件初始化，为了使得每一个事件开始时清零！
        Double_t ClusterGAGGHits_Counts = 0;
        Double_t ClusterGAGGTotalEnergy = 0;
        ClusterGAGGEnergy.clear();//每一个事件开始时清空vector容器！如果不清空会随着事件不断的累加！

        Double_t DeltaEGAGGHits_Counts =0;
        Double_t DeltaEGAGGTotalEnergy = 0;
        DeltaEGAGGEnergy.clear();

        ClusterEnergy = 0;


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
        if (DeltaEGAGGHits_Counts != 0 &&ClusterGAGGHits_Counts != 0 &&entry < 100)
        {
            std::cout << "EventID = " << EventID
                    << " DeltaEGAGGHits_Counts = " << DeltaEGAGGHits_Counts
                    << " DeltaEGAGGTotalEnergy = " << DeltaEGAGGTotalEnergy
                    << " MeV" 
                    << " ClusterGAGGTotalEnergy = " << ClusterGAGGTotalEnergy
                    << " Mev"
                    << " ClusterEnergy = " <<ClusterEnergy
                    << " Mev"
                    <<std::endl;
        }

        // // 打印输出
        // if (DeltaEGAGGHits_Counts != 0 && entry < 100)
        // {
        //     std::cout << "EventID = " << EventID
        //             << " DeltaEGAGGHits_Counts = " << DeltaEGAGGHits_Counts
        //             << " DeltaEGAGGTotalEnergy = " << DeltaEGAGGTotalEnergy
        //             << " MeV" 
        //             << " VectorSize = " << DeltaEGAGGEnergy.size()<< std::endl;
        // }

        // // 打印输出
        // if (ClusterGAGGHits_Counts != 0 && entry < 100)
        // {
        //     std::cout << "EventID = " << EventID
        //             << " ClusterGAGGHits_Counts = " << ClusterGAGGHits_Counts
        //             << " ClusterGAGGTotalEnergy = " << ClusterGAGGTotalEnergy
        //             << " MeV" 
        //             << " VectorSize = " << ClusterGAGGEnergy.size()<< std::endl;
        // }


        // //打印输出
        // if(ClusterGAGGHits_Counts!=0&&entry < 100)
        // {
        //     std::cout << "EventID = " << EventID 
        //               << " ClusterGAGGHits_Counts = " << ClusterGAGGHits_Counts 
        //               <<" {";
        //     for(Int_t i=0;i<cg->GetClusterGAGGMultEnergy();++i)
        //     {
        //         if(i>0) std::cout <<",";
        //         std::cout << cg->GetClusterGAGGEnergy(i) << "MeV";
        //     }
        //     std::cout << "}" << std::endl;
        //}
            
        
    }

    tree->ResetBranchAddresses();
    delete cg;
    inputFile->Close();
    delete inputFile;
}
