#include <iostream>
#include <string>
using namespace std;


int main(){
    string stack;
    string str;
    cin >> str;
    int len = str.length();
    if (len % 2 == 0 || str[len/2] != '@')
    {
        cout << 0;
        return 1;
    }
    int j = 0;
    for (int i = 0; i < len/2; i++)
    {
        if (str[i] == '@')
        {
            cout << 0;
            return 2;
        }
        else{
            stack[j] = str[i];
            j++;
        }
        
    }

    for (int i = len/2+1; i < len; i++)
    {
        if (str[i] == stack[--j]){}
        else
        {
            cout << 0;
            return 3;
        }
        
    }
    cout << 1;
}