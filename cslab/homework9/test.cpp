#include <iostream>
#include <iomanip>
using namespace std;

class Time{
    public:
        int hour ,minute ,second;
        Time(int h = 0,int m = 0,int s = 0):hour(h),minute(m),second(s){}
        Time &operator ++();//front
        Time operator ++(int); //back
        Time &operator +=(const Time&);
        Time &operator -=(const Time&);
        Time &operator --();//front
        Time operator --(int);//back
        friend ostream &operator << (ostream &out,const Time&);
        friend istream &operator >> (istream &in,Time&);
};



istream &operator >> (istream &in,Time& t)
{
    in >> t.hour >> t.minute >> t.second;
    return in;
}

ostream &operator << (ostream &out,const Time& t){
    //string hh,mm,ss;
    //if(t.hour == 0)  hh ="00";
    //out << t.hour << ":" << t.minute << ":" << t.second;
    //printf("%d:%d:%d",t.hour,t.minute,t.second); //how to make blank & '0'?
    // 补零格式：2位数字，不足补0
    out << setw(2) << setfill('0') << t.hour << ":"
        << setw(2) << setfill('0') << t.minute << ":"
        << setw(2) << setfill('0') << t.second;
    setfill(' '); // 恢复默认填充符，避免影响后续输出
    return out;
    //return out;
}
Time& Time::operator ++(){


    ++second;
    int mx = second/60;
    second %= 60;
    minute += mx;
    int hx = minute/60;
    minute %= 60;
    hour += hx;
    hour %= 24;

    return *this;
}
Time Time::operator ++(int){
    int h = hour;
    int m = minute;
    int s = second;
    ++second;
    int mx = second/60;
    second %= 60;
    minute += mx;
    int hx = minute/60;
    minute %= 60;
    hour += hx;
    hour %= 24;
    
    return Time(h,m,s);
}
Time& Time::operator --(){
    if(second > 0) --second;
        else {
            second = 59;
            if(minute > 0) --minute;
            else{
                minute = 59;
                if(hour > 0) --hour;
                else hour = 23;
            }
        }
    return *this;
}
Time Time::operator --(int){
    int h = hour;
    int m = minute;
    int s = second;
    if(second > 0) --second;
        else {
            second = 59;
            if(minute > 0) --minute;
            else{
                minute = 59;
                if(hour > 0) --hour;
                else hour = 23;
            }
        }
    return Time(h,m,s);
}
Time& Time::operator +=(const Time& t){
    second += t.second;
    int mx = second/60;
    second %= 60;
    minute += t.minute + mx;
    int hx = minute/60;
    minute %= 60;
    hour += t.hour + hx;
    hour %= 24;
    return *this; 
}
Time& Time::operator -=(const Time& t){
    if(second > t.second) second -= t.second;
    else
    {
        minute--;
        second = second +60 - t.second;
    }
    if(minute > t.minute) minute -= t.minute;
    else
    {
        hour--;
        minute = minute +60 - t.minute;
    }
    if (hour > t.hour) hour -= t.hour;
    else
    {
        hour = hour + 24 -t.hour;
    }
    
    
    return *this; 
}


int main(){
    Time time1,time2;
    cin >> time1 >> time2;

    time1 += (time2++);

    cout << time1 << endl;

    time1 -= time2;

    cout << time1 << endl;

    ++time2;
    
    cout << time2 << endl;

    time2 += (time1--);


    cout << time2 << endl;//what's the problem?

    --time1;

    cout << time1 << endl;

    cout << (time2 -= time1);
    return 0;
}