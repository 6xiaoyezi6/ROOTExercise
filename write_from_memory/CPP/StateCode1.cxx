//一旦执行了return，当前函数就立即结束，后面的代码不再执行
/*
if-if-if
if-else if
if return-if return
三者的区别

*/

/*
int Function(...)
{
    if (条件1不满足) return 1;
    if (条件2不满足) return 2;
    if (条件3不满足) return 3;

    // 执行实际的计算

    return 0;
}
*/

#include <cmath>
#include <iostream>
#include "Rtypes.h"

using namespace std;

int main()
{
    Double_t Energy = 12;

    //两个if，只要满足都会运行
    //if(Energy!=-999) cout<<"valid 1"<<endl;
    //if(Energy>10)    cout<<"valid 2"<<endl;

    //if-else if
    //第一个if已经成立，后面的else if就不会再进行判断
    // if(Energy!=-999) 
    //     cout<<"valid 1"<<endl;
    // else if(Energy>10)    
    //     cout<<"valid 2"<<endl;

    //if return
    //执行第一个return 1 后，整个函数立即结束，第二个if根本不会执行
    if(Energy!=-999) return 1;
    if(Energy>10)    return 2;

}