#include <iostream>
using namespace std;

class Boat
{
private:
    
public:
    friend int getTotalWeight(int &,int &);
    int weight;
};



class Car
{
    public:
        
        friend int getTotalWeight(int &,int &);
    //private:
        int weight;
};

int getTotalWeight(int& w1,int& w2)
{
    return w1+w2;
}
int main(){
    Boat v1;
    Car v2;
    cin >> v1.weight >> v2.weight;
    
    cout << getTotalWeight(v1.weight , v2.weight);
}