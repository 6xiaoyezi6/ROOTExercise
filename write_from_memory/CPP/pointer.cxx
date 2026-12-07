//指针的定义方法
//typename *pointername = new typename(初始化参数);

//为什么TTree可以传入两个参数？
//因为TTree是一个类，而类可以定义自己的构造函数

// TTree *tree = new TTree("tree", "My Tree");
//看pointer2.cxx


//这个代码的指针指向的是一个简单的数值，用* 进行解引用即可
//而pointer2.cxx中的指针p指向的是一个完整的数值对象

#include <iostream>
using namespace std;

int main()
{
    // 定义指针并动态分配内存
    int *p = new int(10);
    double *E = new double(3.37);

    // 输出指针存储的内存地址
    cout << "Address of int: " << p << endl;
    cout << "Address of double: " << E << endl;

    // *是解引用用于获取指针指向的数值
    cout << "Value of int: " << *p << endl;
    cout << "Value of double: " << *E << endl;

    // 释放动态分配的内存
    delete p;
    delete E;

    return 0;
}

