#include <iostream>
#include <vector>
#include <string>
using namespace std;
int main(){
    string data;
    cin >> data;
    int len = data.length();
    string num = "",cha = "",res;
    for (int i = 0; i < len; i++)
    {
        if (data[i] >= '0' && data[i] <= '9')
        {
            num += data[i];
        }
        else{
            cha += data[i];
        }
    }
    res = num + cha;
    cout << res;
}