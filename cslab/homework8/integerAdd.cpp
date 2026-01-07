#include <iostream>
#include <cstring>
using namespace std;
int main(){
    char n[50];
    cin.getline(n,51);
    int len = strlen(n);
    int x = len;
    --len;
    while(n[len]=='9')
    {
        n[len] = '0';
        --len;
        
    }
    
    if(len >= 0) 
    {
        n[len]++;
        for(int i = 0; i < x; i++)
            cout << n[i];
    }
    else{
        
        cout << "1";
        for(int i = 0; i < x; i++)
            cout << n[i];
    }
    return 0;
}