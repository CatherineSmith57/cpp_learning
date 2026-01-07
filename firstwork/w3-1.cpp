#include <iostream>
using namespace std;

// 华氏度转为摄氏度

int main (){
    int f;
    cout << "输入华氏度，并按下回车键"<<endl;
    cin >> f;
    cout << "这是";
    cout << (f-32)*5.0/9 << "摄氏度" << endl;
    return 0;
}