//指针的定义方法
//typename *pointername = new typename(初始化参数);

//为什么TTree可以传入两个参数？
//因为TTree是一个类，而类可以定义自己的构造函数

#include <iostream>
#include <string>
using namespace std;

class Particle
{
public:
    string Name;
    double Energy;

    // 构造函数
    Particle(string name, double energy)
    {
        Name = name;
        Energy = energy;
    }

    // Getter函数：获取粒子名称
    string GetName()
    {
        return Name;
    }

    // Getter函数：获取粒子能量
    double GetEnergy()
    {
        return Energy;
    }
};

int main()
{   //在使用new创建对象时，就可以传入两个参数
    //自动调用构造函数，并且将"Proton" 和 85.3 传递给构造函数的两个形参
    //Name和Energy是成员变量，而name和energy才是形参
    Particle *p = new Particle("Proton", 85.3);

    cout << p->Name << endl;
    cout << p->Energy << endl;

    cout << "\n";
    // 使用Getter成员函数获取数据
    cout << p->GetName() << endl;
    cout << p->GetEnergy() << endl;

    delete p;
    return 0;
}