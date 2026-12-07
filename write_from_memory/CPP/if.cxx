#include <iostream>

int main()
{
    char ch ;
    int spaces = 0;
    int total =0 ;

    std::cout << "Please enter a sentence:" << std::endl;
    std::cin.get(ch);

    while (ch!='.') {
        if(ch == ' ')  ++spaces ;// ++spaces和spaces +=1，spaces++效果是一样的

        ++total;
        std::cin.get(ch);
    }

    std::cout << std::endl;
    std::cout<<spaces<<" spaces,"<<total << " characters total in sentence";
    std::cout << std::endl;
    return 0;


}