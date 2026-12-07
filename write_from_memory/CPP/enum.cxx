#include <iostream>
using namespace std;
//现代C++推荐使用enum class，而不是使用enum

enum class Particle {
    Proton = 2, //Double_t Proton 是错误
    Neutron =4,
    Alpha = 5
};

int main() 
{
    Particle particle = Particle::Proton;

    if (particle == Particle::Proton) 
    {
        cout << "This is a proton" << endl;
    }

   cout << static_cast<int>(particle) << endl;
   //强制类型转换，enum class不允许隐式转换为整数

    return 0;
}