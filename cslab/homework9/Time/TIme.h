// Time.h 开头加保护宏（宏名建议：文件名大写+下划线，避免冲突）
#ifndef TIME_H    // 如果 TIME_H 未定义
#define TIME_H    // 定义 TIME_H，标记已包含

#include <iostream>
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

#endif