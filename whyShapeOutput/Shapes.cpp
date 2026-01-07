#include <iostream>
using namespace std;
void triangle(int H,int W);
void rectangle(int H,int W);
void parallelogram(int H,int W);
int main(){
    int T;
    cin >> T;
    int h,w;
    char choice;
        
        
    for(int i=1;i<=T;i++)
    {
        cin >> choice >> h >> w;
        switch (choice)
       {
            case 'a':
                triangle(h,w);
                break;
            case 'b':
                rectangle(h,w);
                break;
            case 'c':
                parallelogram(h,w);
            break;
        }

    }
    return 0;
}

void triangle(int H,int W)
{
    int blank = H-1;
    for(int i=1;i<=H;i++)
    {
        for(int j=1;j<=blank;j++)
            cout << " ";
        for(int j=1;j<=2*i-1;j++)
            cout << "*";    //先用数学的方法输出试试，等下再用占位函数（这么叫吗
        blank--;
        cout << endl;
    }
}

void rectangle(int H,int W)
{
    for(int i=1;i<=H;i++)
    {
        for(int j=1;j<=W;j++)
            cout<< "*";
            cout << endl;
    }
        
}

void parallelogram(int H,int W)
{
    int blank = H-1;
    for(int i=1;i<=H;i++)
    {
        for(int j=1;j<=blank;j++)
            cout << " ";
        for(int j=1;j<=W;j++)
            cout << "*";    //先用数学的方法输出试试，等下再用占位函数（这么叫吗
        blank--;
        cout << endl;
    }
}

/*
2
a 5 0
b 1 4
*/