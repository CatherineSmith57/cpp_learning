#ifndef PARALLELOGRAM_H
#define PARALLELOGRAM_H
#endif

#include "Parallelogram.h"
#include <iostream>
using namespace std;

Parallelogram::Parallelogram(int ln,int wi):h(ln),w(wi){}

void Parallelogram::draw()
{
    int blank = h-1;
    for(int i=1;i<=h;i++)
    {
        for(int j=1;j<=blank;j++)
            cout << " ";
        for(int j=1;j<=w;j++)
            cout << "*";    
        blank--;
        cout << endl;
    }
}