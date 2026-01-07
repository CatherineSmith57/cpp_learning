#ifndef TRIANGLE_H
#define TRIANGLE_H
#endif

#include "Triangle.h"
#include <iostream>
using namespace std;

Triangle::Triangle(int h): H(h) {}

void Triangle::draw()
{
    int blank = H-1;
    for(int i=1;i<=H;i++)
    {
        for(int j=1;j<=blank;j++)
            cout << " ";
        for(int j=1;j<=2*i-1;j++)
            cout << "*";    //先用数学的方法输出试试，等下再用占位函数（这么叫吗
        blank--;
        cout << endl;
    }
}