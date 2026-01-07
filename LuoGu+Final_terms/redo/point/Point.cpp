//2026.01.04 < 15min


#include "Point.h"


point::point(int val): value(val){} 
point::~point(){}  
int point::getValue() const{
    return value;
}
void point::setValue(int val){
    value = val;
}

    // 显示方法
void point::  display() const{
    std::cout << "Value: " << value << std::endl;
}

    // 操作符重载
point& point::operator++(){
    value++;
    return *this;
}        // 前缀递增
point point::operator++(int){
    point tp = *this;
    value++;
    return tp;
}      // 后缀递增
point& point::operator--(){
    value--;
    return *this;
}       // 前缀递减
point point::operator--(int){
    point tp = *this;
    value--;
    return tp;
}     // 后缀递减