#include "Shape.h"

class Rectangle: public Shape
{

    public:
        Rectangle(int ln,int wi):h(ln),d(wi) {}
        void draw();
        int h,d;
};
