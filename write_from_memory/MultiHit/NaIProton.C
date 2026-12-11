#include <cstdio>
#include <vector>
#include <algorithm>
#include <iterator>
#include "TFile.h"
#include "TString.h"
#include "TTree.h"
#include "/Users/yemingxin/nptool/NPLib/include/TEspriData.h"

void NaIProton()
{
    TString InputRootPath = "/Volumes/Seagate4TB/EspriResolutionAngleBin/70_71/rootfile/Espri_Ex0.root";
    Long64_t PrintEvents = 200;

    TFile *file = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)file->Get("SimulatedTree");

    TEspriData *espri = nullptr;
    ULong64_t EventID = 0;
    tree->SetBranchAddress("Espri", &espri);
    tree->SetBranchAddress("EventID", &EventID);

    Long64_t PrintedEvents = 0;
    Long64_t Entries = tree->GetEntries();

    std::printf("%6s %10s %12s %8s %10s %8s %18s\n", "No.", "Entry", "EventID", "Side", "CrystalID", "NNaI", "Energy (MeV)");

    for (Long64_t entry = 0; entry < Entries && PrintedEvents < PrintEvents; ++entry)
    {
        tree->GetEntry(entry);

        // 0~6: Right NaI; 7~13: Left NaI
        std::vector<Double_t> naiEnergies(14, 0.0);//14个元素初始值都是0
        std::vector<TEspriNaIHit> *hits = &espri->fEspriNaIHit;

        for (unsigned int i = 0; i < hits->size(); ++i)
        {
            TEspriNaIHit *hit = &hits->at(i);

            if (hit->ParticleName != "proton" || !(hit->Energy > 0.)) continue;

            Int_t CrystalID = hit->CrystalNbr;
            if (CrystalID < 0 || CrystalID >= 7) continue;

            if (hit->EspriNaISide == "Right")
                naiEnergies[CrystalID] += hit->Energy;
            else if (hit->EspriNaISide == "Left")
                naiEnergies[CrystalID + 7] += hit->Energy;
        }

        // 统计有质子能量沉积的NaI晶体数量
        Int_t NNaI = 0;
        for (unsigned int i = 0; i < naiEnergies.size(); ++i)
        {
            if (naiEnergies[i] > 0.) ++NNaI;
        }
        if (NNaI < 1) continue;

        // 获取最大沉积能量及其对应的晶体索引(这里要两行代码，要获得最大能量以及对应的NaIID)
        Int_t BestIndex = std::max_element(naiEnergies.begin(), naiEnergies.end()) - naiEnergies.begin();
        Double_t MaxEnergy = naiEnergies[BestIndex];
        //Double_t MaxEnergy = *std::max_element(naiEnergies.begin(), naiEnergies.end());//如果只获取NaI的最大沉积能量，不需要知道对应的晶体编号，直接写一行即可

        // 确定左右臂和晶体编号
        TString Side;
        if (BestIndex < 7)
            Side = "Right";
        else
            Side = "Left";

        Int_t BestCrystal = BestIndex % 7;

        ++PrintedEvents;
        std::printf("%6lld %10lld %12llu %8s %10d %8d %18.9f\n", PrintedEvents, entry, EventID, Side.Data(), BestCrystal, NNaI, MaxEnergy);
    }

    file->Close();
    delete file;
}