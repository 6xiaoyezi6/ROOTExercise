#include <cstdio>
#include <vector>
#include <algorithm>
#include <numeric>
#include <Rtypes.h>
#include <iostream>


//std::vector<Double_t> Energy(5);	 5 个元素，初始值均为 0
//std::vector<Double_t> Energy(5,2);  5 个元素，初始值均为 2


int main()
{
    std::vector<Double_t> Energy{1,2,3,4,5,9};

    //*是取出来最大的数值
    Double_t max = *std::max_element(Energy.begin(),Energy.end());

    std::cout << " max = " << max <<std::endl;

    //不加*，并减去begin，用于获得最小值的索引
    Int_t minIndex = std::min_element(Energy.begin(), Energy.end()) - Energy.begin();

    std::cout << " minIndex = " << minIndex << std::endl;

    Double_t min = Energy[minIndex];//通过最小值的索引获得最小值
    std::cout << " min = " << min <<std::endl;

    //数组中的元素求和,最后一个参数是求和的一个初始值
    Double_t sum = std::accumulate(Energy.begin(), Energy.end(), 0.0);
    std::cout << " sum = " << sum <<std::endl;


    return 0;
}