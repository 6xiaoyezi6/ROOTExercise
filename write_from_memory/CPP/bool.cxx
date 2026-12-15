#include <iostream>
#include <Rtypes.h>


class Detector{
    public:
    
    //成员变量
    Double_t Energy;

    //构造函数
    Detector()
    {
        Initialize();
    }

    //析构函数: 不能传入参数！
    ~Detector(){}


    //初始化成员函数
    void Initialize()
    {
        Energy =-999;
    }


    //成员函数
    Bool_t Reconstrcut(Double_t E1,Double_t E2)
    {
        Energy = E1+E2;
        return kTRUE;//kTRUE和kFALSE是ROOT定义的布尔常量
                    //对应C++中的true和false
    }

};


int main()
{
    Detector *detector = new Detector();
    Bool_t success = detector->Reconstruct(10.0, 20.0);

    std::cout << success << std::endl;
    std::cout << detector->Energy << std::endl;

    delete detector;
    detector = nullptr;

    return 0;
}