//查找字符串 有意思

#include <iostream>
#include <cstring>
using namespace std;

char swap(char c)
{
    if (c>='A' && c <= 'Z')
        return c+32;
    else return c;
}
char longer[50];
char shorter[20];
int main(){
    
    cin >> longer;
    cin >> shorter;
    bool flag = 0;
    int i=0;
    int sum=0;
    int len_s=0;
    int len_l = 0;
    int j=0;
    while(longer[j]!=0) 
    {
        longer[j] = swap(longer[j]);
        j++;
        len_l++;
    }
    j=0;
    while(shorter[j]!=0) 
    {
        shorter[j] = swap(shorter[j]);
        j++;
        len_s++;
    }
    j=0;
    //cout << sum <<endl;
    int find=0;
    if (len_l<len_s) ;
    else 
    while(i<len_l)
    {
        
        if (longer[i]==shorter[0])
        {
            for(int j=0;j<len_s;j++)
            {
                if (longer[i+j]==shorter[j]) find++;
            }
            if (find == len_s)
            {
                flag=1;
                break;
            }
            else {
                find = 0 ; 
                ++i;
            }   
            

        }
        else ++i;
    }
    if (flag) cout << "YES";
    else cout << "NO";
    return 0;
}