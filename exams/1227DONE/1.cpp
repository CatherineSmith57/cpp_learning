//12.27
//我自己先写了一个，可以运行，但是效率很低多创建了一些变量，占用空间，一些 判断方式也是慢的 ，而且逻辑是错误的
//经过ai修改之后 更简洁 高效
//以下是修改过的版本

#include <iostream>
using namespace std;

int main(){
    string num;
    cin >> num;
    int i = num.size() - 1;
    while ( i >= 0)
    {
        num[i]++;
        if (num[i] > '9')
        {
            num[i] = '0';
            --i;
        }
        else{
            break;
        }
        
    }
    //cout << num[0] << endl;
    if (i < 0)
        cout << '1' << num;
    else
        cout << num;
}