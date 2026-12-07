#include <iostream>
using namespace std;

enum class Detector {
    SSD,//这样没写等于多少的，第一个对应整数0
    NaI,//第二个对应整数1
    Plastic//第三个对应整数2
};

//Detector detector = Detector::NaI;
//数据结构，数据变量，初始值

//判断探测器类型、粒子类型、拟合模型、分析模式等固定类别，推荐使用switch（通常enum搭配switch）
//判断能量范围、角度范围、事件筛选条件等复杂的物理条件，推荐使用if-else

double Calibration(Detector detector, double ADC)//函数
{
    switch (detector)//类似if-else
    {
        case Detector::SSD:     return ADC * 0.12 + 0.5; //格式  case label1 :statement
        case Detector::NaI:     return ADC * 0.25 + 1.2;
        case Detector::Plastic: return ADC * 0.08 + 0.3;
        default: return -999;
    }
}

int main()
{
    double Energy = Calibration(Detector::NaI, 1000);
    cout << Energy << endl;

    return 0;
}



/*

double Calibration(Detector detector, double ADC)
{
    if (detector == Detector::SSD)           return ADC * 0.12 + 0.5;

    else if (detector == Detector::NaI)      return ADC * 0.25 + 1.2;

    else if (detector == Detector::Plastic)  return ADC * 0.08 + 0.3;

    else                                     return -999;
}

*/