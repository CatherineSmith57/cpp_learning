//26.1.5
//委托构造 test

#include <iostream>
using namespace std;
class toCons
{
private:
    int num;
    char letter;
    bool evil_or_not;
public:
    toCons(int num,char letter,bool eon): num(num), letter(letter), evil_or_not(eon){cout << "Version 1" << endl;}
    toCons():toCons(0,'a',1){ cout << "1. No: 1" << endl; }
    toCons(int n):toCons(n,'z',0){ cout << "1. No: 2" << endl; }
    // toCons(int n):num(n){cout << "Version 2" << endl;}
    // toCons():toCons(0){ cout << "2. No: 1" << endl; }
    void dispaly(){
        cout << num << " " << letter << " " << evil_or_not << endl;
    }
    ~toCons(){}
};

int main(){
    int COUT = 1;
    cout << COUT << endl;
    toCons a1;
    toCons a2(2026,'k',0);
    toCons a3(12);
    toCons a4(a2);
    a1.dispaly();
    a2.dispaly();
    a3.dispaly();
    a4.dispaly();
}
