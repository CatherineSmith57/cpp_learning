//12.25
//字符串练习
//getline 注意！
#include <iostream>
#include <string>
#include <cstring>
#include <sstream>
using namespace std;
char compare1(char& x,int& cnt,char& self)
{
    if (cnt == 0)
    {
        cnt++;
        switch (x)
        {
        case 'a':
            return 'a';
            break;
        case 'b':
            return 'b';
            break;
        case 'c':
            return 'c';
            break;
        default:
            return self;
            break;
        }
    }
    else return self;
    
}
char compare2(char& x,int& cnt,char& self)
{
    if (cnt > 0)
    {
        cnt++;
        switch (x)
        {
        case 'a':
            return 'a';
            break;
        case 'b':
            return 'b';
            break;
        case 'c':
            return 'c';
            break;
        default:
        return self;
            break;
        }
    }
    return self;
    
}
int getnum(char& x){
    if (x - '0' >= 0 && x - '9' <= 0)
    {
        return static_cast<int> (x - '0');
    }
    else return 0;
}
int main(){
    string a,aa;
    int na = 0,nb = 0,nc = 0;
    cin >> aa;
    istringstream str(aa);
    
    
    while (getline(str,a,';'))
    {
        int n = 0;
        char c1 = '0',c2 = '0';
        int cnt = 0;
        for (size_t i = 0; i < a.length(); i++)
        {
            char &x = a[i];
            c2 = compare2(x,cnt,c2);
            c1 = compare1(x,cnt,c1);
            n = getnum(x);
        }
        switch (c1)
        {
        case 'a':
            if (c2 != '0')
            {
                if (c2 == 'a') na = na;
                else if (c2 == 'b') na = nb;
                else if (c2 == 'c') na = nc;
            }
            else na = n;
            break;
        case 'b':
            if (c2 != '0')
            {
                if (c2 == 'a') nb = na;
                else if (c2 == 'b') nb = nb;
                else if (c2 == 'c') nb = nc;
            }
            else nb = n;
            break;
        case 'c':
            if (c2 != '0')
            {
                if (c2 == 'a') nc = na;
                else if (c2 == 'b') nc = nb;
                else if (c2 == 'c') nc = nc;
            }
            else nc = n;
            break;
        default:
            break;
        }
    }
    printf("%d %d %d",na,nb,nc);
}
//a:=3;b:=4;c:=5;