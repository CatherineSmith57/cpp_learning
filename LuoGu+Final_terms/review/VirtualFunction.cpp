//26.1.5
//two virtual functions test

#include <iostream>
using namespace std;

class CatMii
{
    public:
        virtual void display(){ cout << "Mii" << '\n';}
};

class CatMiao
{
    public:
        void display(){ cout << "Miao" << '\n';}
};

class CatWoo: public CatMiao , public CatMii{
    public:
    CatWoo(){}
    void display() override{cout << "Woo" << '\n';}
};

int main(){
    CatWoo woo;
    CatMiao *miao = &woo;
    miao->display();
    CatMii *mii = &woo;
    mii->display();
}