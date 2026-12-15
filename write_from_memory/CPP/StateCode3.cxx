#include <iostream>
#include <vector>
#include <Rtypes.h>
//将   Double_t &ProtonEnergy（引用传递）
//改为 Double_t *ProtonEnergy（指针传递），ProtonEnergy 现在是一个指针，所以需要使用*解引用，修改它所指向的变量
//Int_t ReconstructEnergy(Double_t PlasticEnergy, Double_t CopperEnergy, Double_t NaIEnergy, Double_t *ProtonEnergy)
Int_t ReconstructEnergy(Double_t PlasticEnergy, Double_t CopperEnergy, Double_t NaIEnergy, Double_t &ProtonEnergy)
{
    if (PlasticEnergy <= 0) return 1;
    if (CopperEnergy <= 0) return 2;
    if (NaIEnergy <= 0) return 3;

    ProtonEnergy = PlasticEnergy + CopperEnergy + NaIEnergy;
    //*ProtonEnergy = PlasticEnergy + CopperEnergy + NaIEnergy;

    return 0;
}

int main()
{
    std::vector<Double_t> PlasticEnergy{2, 0, 3, 2, 4, 0};
    std::vector<Double_t> CopperEnergy{15, 12, 0, 14, 16, 0};
    std::vector<Double_t> NaIEnergy{80, 75, 70, 0, 85, 0};

    Int_t StatusCounts[4] = {0};

    for (Int_t i = 0; i < PlasticEnergy.size(); ++i)
    {
        Double_t ProtonEnergy = -999;

        Int_t Status = ReconstructEnergy(PlasticEnergy[i], CopperEnergy[i], NaIEnergy[i], ProtonEnergy);
        //Int_t Status = ReconstructEnergy(PlasticEnergy[i], CopperEnergy[i], NaIEnergy[i], &ProtonEnergy);

        Bool_t Valid = (Status == 0);

        ++StatusCounts[Status];

        std::cout << "EventID = " << i << " Status = " << Status << " Valid = " << Valid << " ProtonEnergy = " << ProtonEnergy << std::endl;
    }

    std::cout << "\n========== Summary ==========" << std::endl;
    std::cout << "Successful Events: " << StatusCounts[0] << std::endl;
    std::cout << "Missing Plastic:   " << StatusCounts[1] << std::endl;
    std::cout << "Missing Copper:    " << StatusCounts[2] << std::endl;
    std::cout << "Missing NaI:       " << StatusCounts[3] << std::endl;

    return 0;
}


/*
声明时使用*	    Double_t *p	声明指针
声明时使用&	    Double_t &r	声明引用
表达式中使用*	*p	获取指针指向的变量
表达式中使用&	&Energy	获取变量的地址
*/

/*
引用传递===============================
void Calculate(Double_t &E)
{
    E = 100;
}

Double_t Energy = 10;
Calculate(Energy);


指针传递===============================
因为 Calculate() 函数的参数是指针，所以需要使用 &Energy 获取 Energy 的内存地址，然后将地址传入函数
这里的类型不是 Double_t，而是 Double_t *，表示指向 Double_t 类型变量的指针
void Calculate(Double_t *E)
{
    *E = 100;
}
Double_t Energy = 10;
Calculate(&Energy);

*/