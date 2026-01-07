#include <iostream>
#include <cmath>
using namespace std;

//重载 取最大值
int maxl(int a,int b);
int maxl(int a,int b,int c);
double maxl(double a,double b);
int main(){
    int n1,n2,n3;
    double m1,m2;
    cout << "输入三个整数后回车" << endl;
    cin >> n1 >> n2 >> n3;
    cout << maxl(n1,n2,n3) <<endl;
    cout << "输入两个整数后回车" << endl;
    cin >> n1 >> n2 ;
    cout << maxl(n1,n2)<<endl;
    cout << "输入两个实数后回车" << endl;
    cin >> m1 >> m2 ;
    cout << maxl(m1,m2)<<endl;
    return 0;
}
int maxl(int a,int b)
{
    return a>b ? a:b;
}

double maxl(double a,double b)
{
    return a>b ? a:b;
}
int maxl(int a,int b,int c)
{
    if(a>=b && a>=c) return a;
    else if(b>=a && b>=c) return b;
    else return c;
    
}