//12.25
//小写变大写 字符串练习

#include <iostream>
#include <string>
#include <cstring>
using namespace std;
int main(){
    char c[100];
    //string a;
    cin >> c;
    for (size_t i = 0; i < strlen(c); i++)
    {
        char &x = c[i];
        if (x - 'a' >= 0 && x - 'z' <= 0)
        {
            x  = static_cast<char>( x - 32);
        }
        
    }
    
    
    printf("%s",c);
}