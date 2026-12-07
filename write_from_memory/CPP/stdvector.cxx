#include <vector>
#include <numeric>
#include <algorithm>
#include "RtypesCore.h"
#include <iostream>

std::vector<Double_t> Energy = {5,75,80};

int main()
{
    Double_t first = Energy.front();
    Double_t sum   = std::accumulate(Energy.begin(), Energy.end(), 0.0);
    Double_t maximun = *std::max_element(Energy.begin(), Energy.end());

    std::cout << "first = " << first << "   sum=" << sum << "   max=" <<maximun << std::endl;
    return 0;
}