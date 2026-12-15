#include <iostream>
#include <Rtypes.h>

Int_t CheckEnergy(Double_t Energy)
{
    if(Energy<0) return 1;
    if(Energy == 0) return 2;
    if(Energy >10) return 3;

    //前面所有的异常条件都没有满足，因此函数返回 0，表示能量检查成功
    //大于0小于10的都会返回0
    return 0;//写return 666也是可以的，
}

int main()
{
    Double_t Energy =-10;
    Int_t Status =CheckEnergy(Energy);

    std::cout << "Status = " << Status << std::endl;

    if (Status == 0) std::cout << "Valid Energy" << std::endl;
    if (Status == 1) std::cout << "Negative Energy" << std::endl;
    if (Status == 2) std::cout << "Zero Energy" << std::endl;
    if (Status == 3) std::cout << "Energy Out of Range" << std::endl;

    return 0;

}