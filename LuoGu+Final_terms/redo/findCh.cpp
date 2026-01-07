// 12.31
// less than 10 min


#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
void Myfind(string & str, string & ch)
{
    int len = str.length() - ch.length() + 1;
    int chL = ch.length();
    bool f = 1;
    for (size_t i = 0; i < len; i++)
    {
        if (str.substr(i,chL) == ch)
        {
            cout << i << " ";
            f = 0;
        }
        
    }
    if (f)
    {
        cout << "NULL";
    }
    
}
int main(){
    string str;
    string ch;
    cin >> str >> ch;
    Myfind(str,ch);

}