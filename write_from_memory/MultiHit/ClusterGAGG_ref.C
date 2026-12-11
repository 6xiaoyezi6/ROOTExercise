//用于交叉验证ClusterGAGG.C
#include "TClusterGAGGData.h"
#include "TString.h"
#include "TFile.h"
#include "TTree.h"
#include <iostream>
#include <vector>

void ClusterGAGG_ref()
{
    TString InputRootPath = "./Input/ClusterGAGG.root";
    TFile *inputFile = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)inputFile->Get("SimulatedTree");

    TClusterGAGGData *cg = nullptr;
    tree->SetBranchAddress("ClusterGAGG", &cg);

    Long64_t entries = tree->GetEntries();
    for (Long64_t entry = 0; entry < entries; ++entry) {
        tree->GetEntry(entry);

        // 接口返回常量引用：保留 const，不复制整个列表。
        const std::vector<TClusterGAGGHit> &hits = cg->GetClusterGAGGHits();
        Long64_t ClusterGAGGHits_Counts = 0;

        for (std::size_t i = 0; i < hits.size(); ++i) {
            const TClusterGAGGHit *hit = &hits[i];
            if (hit->ClusterGAGGType != "ClusterGAGG")  continue;
            ++ClusterGAGGHits_Counts;
        }

        // 打印输出：与 ClusterGAGG.C 使用相同的事件范围和格式。
        if (ClusterGAGGHits_Counts != 0 && entry < 100) {
            std::cout << "EventID = " << entry
                      << " ClusterGAGGHits_Counts = " << ClusterGAGGHits_Counts
                      << " {";

            Long64_t PrintedHits = 0;
            for (std::size_t i = 0; i < hits.size(); ++i) {
                const TClusterGAGGHit *hit = &hits[i];
                if (hit->ClusterGAGGType != "ClusterGAGG")
                    continue;

                if (PrintedHits > 0)
                    std::cout << ",";

                std::cout << hit->Energy << "MeV";
                ++PrintedHits;
            }
            std::cout << "}" << std::endl;
        }
    }

    tree->ResetBranchAddresses();
    delete cg;
    inputFile->Close();
    delete inputFile;
}
