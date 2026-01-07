#include <iostream>
using namespace std;
//这是错误的汉诺塔

//将left针的最上面一个盘子移动到right针上
void move(char left,char right)
{
    cout << left << "-->" << right;
    cout << endl;
}
//将n个盘子从left针移动到right针，以medium针作为中转
void hanoi(int n,char left,char medium,char right)
{
    if(n==1) move(left,right);
    else{
        hanoi(n-1,left,right,medium);//这层递归没动为什么这样调用
        move(left,right);              //这层递归没动为什么这样调用
        hanoi(n-1,medium,left,right);//这层递归没动为什么这样调用
    }
}
int main() {
    int num;
    cout << "Please enter an integer.";
    cin >> num;
    cout << "That's how it works."<<endl;
    hanoi(num,'A','B','C');
    return 0;
}
