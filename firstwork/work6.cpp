#include <iostream>
using namespace std;

//九九乘法表

int main(){
    cout << "这是一个九九乘法表" << endl;
    for (int i=1;i<=9;i++)
        for (int j=i;j<=9;j++)
        {
            cout << i << "*" << j << "=" << i*j << endl;
        }
        return 0;
}