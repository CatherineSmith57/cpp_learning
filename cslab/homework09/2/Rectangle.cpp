#ifndef RECTANGLE_H
#define RECTANGLE_H
#endif

#include "Rectangle.h"
#include <iostream>
using namespace std;
void Rectangle::draw()
{
    for(int i=0;i<h;i++)
    {
        for(int j=0;j<d;j++)
            cout << "*";
        cout << endl;
    }
}