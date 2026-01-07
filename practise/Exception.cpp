// 2025.12.24 
//Christmas Eve

#include <iostream>
using namespace std;

int addition(const int &a,const int& b) noexcept
{
    return a+b;
}

int division(const int& a, const int& b ) //throw(char)
{
    if (b == 0)
    {
        throw '!';
    }
    else return a/b;
}

int main(){
    try
    {
        cout << addition(3,9) <<'\n';
        cout << division(8,4) << '\n';
        cout << division(4,0) << '\n';
    }
    catch(const char e)
    {
        std::cerr << e << '\n';
        cout << "HaHa!!! Interesting!!!";
    }
    
}