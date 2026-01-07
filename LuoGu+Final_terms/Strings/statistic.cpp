//标题统计
//12.26
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
int main(){
    string s;
    getline(cin , s);
    istringstream str(s);
    int len = 0;
    while (getline(str,s,' '))
    {
        len += s.length(); 
    }
    cout << len;
}