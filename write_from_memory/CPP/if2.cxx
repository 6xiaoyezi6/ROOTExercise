#include <iostream>
#include <string>
using namespace std;

int main()
{
    string sentence;
    int spaces = 0;
    int total = 0;

    cout << "Please enter a sentence:" << endl;
    getline(cin, sentence);

    for (int i = 0; i < sentence.size(); ++i)
    {
        if (sentence[i] == '.') break;
        if (sentence[i] == ' ') ++spaces;
        ++total;
    }

    cout << spaces << " spaces, " << total
         << " characters total in sentence" << endl;

    return 0;
}

/*
两个独立的if：两个条件分别判断，两个代码块都有可能执行。
if-else：两个分支互斥，只能执行其中一个代码块


*/