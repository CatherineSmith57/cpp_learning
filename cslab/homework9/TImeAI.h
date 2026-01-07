#ifndef TIME_H  // 防止头文件重复包含（关键！否则多文件编译会报错）
#define TIME_H
#include <iostream>
#include <iomanip>
using namespace std;

class Time {
public:
    int hour, minute, second;

    // 构造函数：带合法性校验
    Time(int h = 0, int m = 0, int s = 0) : hour(h), minute(m), second(s) {
        // 修正秒数
        int m_add = second / 60;
        second %= 60;
        if (second < 0) {
            second += 60;
            m_add--;
        }
        // 修正分钟
        minute += m_add;
        int h_add = minute / 60;
        minute %= 60;
        if (minute < 0) {
            minute += 60;
            h_add--;
        }
        // 修正小时
        hour += h_add;
        hour %= 24;
        if (hour < 0) {
            hour += 24;
        }
    }

    // 前置自增：返回引用
    Time& operator++() {
        *this += Time(0, 0, 1);
        return *this;
    }

    // 后置自增：返回临时对象
    Time operator++(int) {
        Time temp = *this;
        ++(*this);
        return temp;
    }

    // 前置自减：返回引用
    Time& operator--() {
        *this -= Time(0, 0, 1);
        return *this;
    }

    // 后置自减：返回临时对象
    Time operator--(int) {
        Time temp = *this;
        --(*this);
        return temp;
    }

    // += 运算符：参数加 const
    Time& operator+=(const Time& t) {
        second += t.second;
        int m_add = second / 60;
        second %= 60;
        if (second < 0) {
            second += 60;
            minute--;
        }
        minute += t.minute + m_add;
        int h_add = minute / 60;
        minute %= 60;
        if (minute < 0) {
            minute += 60;
            hour--;
        }
        hour += t.hour + h_add;
        hour %= 24;
        if (hour < 0) {
            hour += 24;
        }
        return *this;
    }

    // -= 运算符：参数加 const
    Time& operator-=(const Time& t) {
        second -= t.second;
        if (second < 0) {
            second += 60;
            minute--;
        }
        minute -= t.minute;
        if (minute < 0) {
            minute += 60;
            hour--;
        }
        hour -= t.hour;
        if (hour < 0) {
            hour += 24;
        }
        if (minute < 0) {
            minute += 60;
            hour--;
            if (hour < 0) hour += 24;
        }
        if (second < 0) {
            second += 60;
            minute--;
            if (minute < 0) {
                minute += 60;
                hour--;
                if (hour < 0) hour += 24;
            }
        }
        return *this;
    }

    // 友元输出运算符：参数加 const
    friend ostream& operator<<(ostream& out, const Time& t) {
        out << setw(2) << setfill('0') << t.hour << ":"
            << setw(2) << setfill('0') << t.minute << ":"
            << setw(2) << setfill('0') << t.second;
        out << setfill(' '); // 恢复默认填充符
        return out;
    }

    // 友元输入运算符
    friend istream& operator>>(istream& in, Time& t) {
        in >> t.hour >> t.minute >> t.second;
        // 输入后修正非法值
        Time temp(t.hour, t.minute, t.second);
        t.hour = temp.hour;
        t.minute = temp.minute;
        t.second = temp.second;
        return in;
    }
};

#endif // TIME_H