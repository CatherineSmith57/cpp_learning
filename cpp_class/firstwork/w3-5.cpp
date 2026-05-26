#include <iostream>
using namespace std;
#define NUM 1357

//猜数字游戏

int guess;
int a,b,c,d;
int na,nb,nc,nd;
int n;


bool GuessNumber();

int main(){
    cout << "欢迎来到猜数字游戏" << endl;
    cout <<"请输入一个四位数，各位上的数字不同"<<endl;
    
    cin >> n;

    na = NUM / 1000 ;
    nb = NUM / 100 % 10 ;
    nc = NUM / 10 % 10 ;
    nd = NUM % 10 ;
    //比较用
    
    
    
    //bool flag=0;
    while(!GuessNumber())
    {
        cout << "再试一次" << endl;
        cin >> n;
    }

    cout << guess;
     
    //system("pause");
    return 0;
}

bool GuessNumber() {
    int ta=0;
    a = n / 1000 ;
    b = n / 100 % 10 ;
    c = n / 10 % 10 ;
    d = n % 10 ;
    //  获取各位数字
    if(a==na) ta++;
    if(b==nb) ta++;
    if(c==nc) ta++;
    if(d==nd) ta++;
    guess++;
    if (ta < 4) return 0;
    else return 1;

    
}