#include <iostream>
using namespace std;

int main(){
    cout <<"请输入一个四位数，各位上的数字不同"<<endl;
    char a,b,c,d;
    cin>>a>>b>>c>>d;
    int ta=0,tb=0;
    
    if(a=='1') ta++;
    if(b=='3') ta++;
    if(c=='5') ta++;
    if(d=='7') ta++;
    //cout << char(a) << endl;
    
    for(int j=1;j<=7;j+=2)
    {
        if(a==j+'0' && j!=1) tb++;
        if(b==j+'0' && j!=3) tb++;
        if(c==j+'0' && j!=5) tb++;
        if(d==j+'0' && j!=7) tb++;
    }
     
    cout << ta <<"A" << tb <<"B";
    //system("pause");
    return 0;
}