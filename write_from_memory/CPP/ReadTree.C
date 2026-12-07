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

void Analyze()
{
    TString InputRootPath = "input.root";
    TFile *inputFile = TFile::Open(InputRootPath.Data(), "READ");
    TTree *tree = (TTree*)inputFile->Get("tree");

    Double_t value = 0;
    TReactionConditions *rc = nullptr;

    tree->SetBranchAddress("branchName", &value);
    tree->SetBranchAddress("ReactionConditions", &rc);

    Long64_t entries = tree->GetEntries();
    for (Long64_t entry = 0; entry < entries; ++entry) {
        tree->GetEntry(entry);
        
    }

    tree->ResetBranchAddresses();
    delete rc;
    inputFile->Close();
    delete inputFile;
}