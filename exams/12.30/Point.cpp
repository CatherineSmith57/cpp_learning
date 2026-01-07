// 12.30 shit

#include <iostream>
using namespace std;

class Point
{
private:
    int x,y;
    
public:
    Point(int x = 0,int y = 0): x(x),y(y){} 
    ~Point() = default;
    Point & operator++(){
        ++x;
        ++y;
        return *this;
    }
    Point operator++(int){
        Point tp = *this;
        ++x;
        ++y;
        return tp;
    }
    Point & operator--(){
        --x,--y;
        return *this;
    }
    Point operator--(int){
        Point tp = *this;
        --x;--y;
        return tp;
    }
    friend ostream & operator<<(ostream & out,const Point& p){
        out << '(' << p.x << ',' << p.y << ')';
        return out;
    }
};

int main(){
    Point p1(2025,2026);

    cout << p1++ << endl;
    cout << ++p1 << endl;

    cout << --p1 << endl;
    cout << p1-- << endl;
    cout << "HAPPY NEW YEAR!";
}
