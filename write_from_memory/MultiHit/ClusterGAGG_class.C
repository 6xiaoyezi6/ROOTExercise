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

class ClusterGAGGEnergyReconstruct
{
    public:
    //ClusterGAGG
    std::vector<Double_t> ClusterGAGGEnergy;
    Double_t ClusterGAGGHits_Counts;
    Double_t ClusterGAGGTotalEnergy;

    //DeltaEGAGG
    std::vector<Double_t> DeltaEGAGGEnergy;
    Double_t DeltaEGAGGHits_Counts;
    Double_t DeltaEGAGGTotalEnergy;

    //Cluster
    Double_t ClusterEnergy;

    ClusterGAGGEnergyReconstruct()
    {
        Initialize();
    }
    

    ~ClusterGAGGEnergyReconstruct(){}

    //成员函数,注意这里面不能再写Double_t了！
    //是否使用 Double_t，取决于是在定义一个新变量，还是在修改一个已经存在的变量！
    //若这个变量已经存在，则不要再重复的使用Double_t
    void Initialize()
    {
        ClusterGAGGHits_Counts = 0;
        ClusterGAGGTotalEnergy = 0;
        ClusterGAGGEnergy.clear();//每一个事件开始时清空vector容器！如果不清空会随着事件不断的累加！

        DeltaEGAGGHits_Counts =0;
        DeltaEGAGGTotalEnergy = 0;
        DeltaEGAGGEnergy.clear();

        ClusterEnergy = 0;   
    }

    //成员函数,要传入参数
    Bool_t Reconstruct(TClusterGAGGData *cg)
    {
        Initialize();
        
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
        if (ClusterGAGGHits_Counts == 0 || DeltaEGAGGHits_Counts == 0) return false;

        return true;
    };


};


void ClusterGAGG_class()
{
    TString InputRootPath = "./Input/ClusterGAGG.root";
    TFile *inputFile = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)inputFile->Get("SimulatedTree");

    TClusterGAGGData *cg = nullptr;
    tree->SetBranchAddress("ClusterGAGG", &cg);

    //new：动态分配对象所需的内存,初始化对象，自动执行构造函数
    ClusterGAGGEnergyReconstruct *detector = new ClusterGAGGEnergyReconstruct();

    Double_t EventID =0;
    Long64_t entries = tree->GetEntries();

    for(Long64_t entry = 0;entry<entries;entry++)
    {
        tree->GetEntry(entry);
        EventID = entry;
        Bool_t success = detector->Reconstruct(cg);

        if(success&&entry<100)
        {
            std::cout << "EventID = " << EventID
                    << " DeltaEGAGGHits_Counts = " << detector->DeltaEGAGGHits_Counts
                    << " DeltaEGAGGTotalEnergy = " << detector->DeltaEGAGGTotalEnergy
                    << " MeV" 
                    << " ClusterGAGGTotalEnergy = " << detector->ClusterGAGGTotalEnergy
                    << " Mev"
                    << " ClusterEnergy = " <<detector->ClusterEnergy
                    << " Mev"
                    <<std::endl;
        }
    }

    delete detector;
    tree->ResetBranchAddresses();
    delete cg;
    inputFile->Close();
    delete inputFile;


};