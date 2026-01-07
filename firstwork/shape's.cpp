#include <iostream>
using namespace std;
int main(){
    cout << "从以下三个图形中选择一个图形输入。例：a"<< endl;
    cout << "a.圆  b.长方形  c.正方形" << endl;
    char n;
    cin >> n;
    double r,w,l,a;
    switch(n)
    {
        case 'a':
            cout << "输入半径" << endl;
            cin >> r;
            cout << "圆的面积是：";
            cout << (r*r*3.14);
            break;
        case 'b':
            cout << "输入长和宽" << endl;
            cin >> l >> w;
            cout << "长方形的面积是：";
            cout << w*l;
            break;
        case 'c':
            cout << "输入边长" << endl;
            cin >> a;
            cout << "正方形的面积是：";
            cout << a*a;
            break;
    }
    return 0;
}