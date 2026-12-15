#include "Rtypes.h"
#include <iostream>

Bool_t Calculate(Double_t E1, Double_t E2, Double_t *TotalEnergy)
{
    if (E1 <= 0) return false;
    if (E2 <= 0) return false;

    *TotalEnergy = E1 + E2;

    return true;
}

int main()
{
    Double_t Energy1 = 10;
    Double_t Energy2 = 20;
    Double_t TotalEnergy = -999;

    Bool_t Valid = Calculate(Energy1, Energy2, &TotalEnergy);

    std::cout << "Valid = " << std::boolalpha << Valid << std::endl;
    std::cout << "TotalEnergy = " << TotalEnergy << std::endl;
}
