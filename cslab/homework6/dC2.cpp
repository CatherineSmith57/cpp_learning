#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

string a; // string类型会自动管理内存，不需要额外设置大小
int n;

class Date
{
    public:
    int year,month,date;

};

int monthCalculation(int m);
int yearCalculation(int y);
void setNumber(int date,int month,int year );

bool isLeapYear(int year)
{
    if((year%4==0 && year%100!=0) || year%400==0) 
        return 1;
    else return 0;
}
int daysInWhichMonth(int month,int year)
{
    switch (month)
    {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 2:
        if(isLeapYear(year)) return 29;
        else return 28;
    default:
        return 30;
    }
}
void dateCalculation(int &date,int &month,int &year)
{
    int days = daysInWhichMonth(month,year);
    
    if(n <= days - date)
    {
        date += n;
        
    }
    else{
        n-=(days - date + 1);
        date = 1;
        //前面这里错了 日期计算逻辑错误 ：原来的递归实现中，在修改date值后再计算剩余天数，导致逻辑错误。改为使用循环实现，并确保天数计算的正确性
        month = monthCalculation(month);
        if(month == 1)
            year = yearCalculation(year);
        //setNumber(date,month,year);
        if (n>0) 
            dateCalculation(date,month,year);
        
    }
    setNumber(date,month,year);
}

void setNumber(int date,int month,int year){
        a[6] = date/10+'0';
        a[7] = date%10 +'0';
        for(int i=3;i>=0;i--)
        {
            a[i] = year%10 + '0';
            year/=10;
        }
        a[4] = month/10+'0';
        a[5] = month%10 +'0';
}

int monthCalculation(int m)
{
    if(m < 12) return ++m;
    else return 1;
}

int yearCalculation(int y){
    if(y >= 9999)
    {
        cout << "out of limitation!";
        exit(0);
    }
    else return ++y;

}

int main(){
    
    
    int year,month,date;
    cin >> a >> n;
    year = 1000*int(a[0]-'0')+ 100 * int(a[1]-'0') + 10*int(a[2]-'0') + int(a[3]-'0');
    month = 10*int(a[4]-'0') + int(a[5]-'0');
    date = 10*int(a[6]-'0') + int(a[7]-'0');
    //cout << date <<endl;
    //year = yearCalculation();
    //month = monthCalculation();
    //date = 
    dateCalculation(date,month,year);
    cout << a;
    
    return 0;
}
