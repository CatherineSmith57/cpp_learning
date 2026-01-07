#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

// class Animal{
//     public:
//         int age;

// };

// class Dog: public Animal{
//     public:
//         void setAge(int);
// };

class BaseClass{
    public:
        int Number;
        BaseClass(){}
        ~BaseClass(){}
};

class DerivedClass:public BaseClass{
    using BaseClass::BaseClass;
};

// void Dog::setAge(int n){
//     age = n;
// }

int main(){
    DerivedClass b;
    BaseClass a;
    
    return 0;
}