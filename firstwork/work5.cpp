// Updated 12.25

#include <iostream>
using namespace std;

//输出具体的时间 用结构体
struct Time
    {
        int year,month,day,hour,minute,second;
    }in;
int main(){
    
    cout << "请输入年 月 日 时 分 秒" << endl;
    cout << "例如： 2025 11 01 15 45 58" <<endl;
    cin >> in.year >> in.month >> in.day >> in.hour >> in.minute >> in.minute;
    cout << in.year <<"年"<< in.month << "月"<< in.day <<"日 "<<  in.hour << ":" << in.minute << ":"<< in.minute;
    return 0;
}