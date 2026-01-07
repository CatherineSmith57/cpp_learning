#include <iostream>
using namespace std;
class Point{
    public:
        double x,y;
        Point(double inix = 0, double iniy = 0):x(inix), y(iniy){}
        ~Point(){}
        Point operator++();// 前置
        Point operator++(int);// 后置
        Point operator--();// 前置
        Point operator--(int);// 后置
        friend ostream& operator<<(ostream& out, const Point& p);
        
};
Point Point::operator++(){ // 前置
    ++x;
    ++y;
    return Point(x,y);
}
Point Point::operator++(int){
    Point p = *this;
    ++x;
    ++y;
    return p;
}
Point Point::operator--(){ // 前置
    --x;
    --y;
    return Point(x,y);
}
Point Point::operator--(int){
    Point p = *this;
    --x;
    --y;
    return p;
}
ostream& operator<<(ostream& out, const Point& p){
    out << "(" << p.x << "," << p.y << ")";
    return out;
}
int main(){
    Point p1(1,1);
    cout << p1++ << endl; // (1,1)->(2,2)
    cout << ++p1 << endl; // (3,3)
    cout << p1-- << endl; // (3,3)->(2,2)
    cout << --p1 << endl; // (1,1)
    return 0;
}