#include <map>
#include <iostream>
#include<cstring>
using namespace std;

int DeleteSame(char *oldstr,char *newstr)
{
    map<char,int> vessel;
    int j = 0;
    for (size_t i = 0; i < strlen(oldstr); i++)
    {
        char c = oldstr[i];
        if ( vessel.find(c) == vessel.end())
        {
            newstr[j] = c;
            j++;
            vessel[c] = 1; //键值对，直接把变量当作键
        }
       
        
    }
    newstr[j] = '\0';
    return strlen(oldstr) - j; //strlen(oldstr) 包括'\0'
}

int main (){
    char oldstr[50];
    char newstr[50];
    cin >> oldstr;
    
    
    
    int num;
    num = DeleteSame(oldstr,newstr);
    cout << newstr << " " << num;
}