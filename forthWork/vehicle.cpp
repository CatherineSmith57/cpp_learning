#include <iostream>
using namespace std;

class Vehicle{
    public:
        int maxSpeed;
        int weight;
        virtual void run(){};
        virtual void stop(){};
        Vehicle(int m = 50, int  w = 100):maxSpeed(m), weight(w){}
        ~Vehicle(){}
        
};


class Bicycle: virtual public Vehicle{
    public:
        int height;
        using Vehicle::Vehicle;
        virtual void run();
        virtual void stop();
};
void Bicycle::run(){
    cout << endl;
    cout << "The bicycle's weight is " << weight << endl;
    cout << "The bicycle's max speed is " << maxSpeed << endl;
    cout << "The bicycle's height is " << height << endl;
}
void Bicycle::stop(){
    cout << "The bicycle stops!" << endl;
}
class Motorcar: virtual public Vehicle{
    public:
        int seatNum;
        using Vehicle::Vehicle;
        virtual void run();
        virtual void stop();

} ;
void Motorcar::run(){
    cout << endl;
    cout << "The motorcar's weight is " << weight << endl;
    cout << "The motorcar's max speed is " << maxSpeed << endl;
    cout << "The motorcar's seat number is " << seatNum << endl;
}
void Motorcar::stop(){
    cout << "The motorcar stops!" << endl;
}
class Mortorcycle: public Bicycle, public Motorcar{
    public:
        int speed;
        using Bicycle::Bicycle;
        using Motorcar::Motorcar;
        virtual void run();
        virtual void stop();

};

void Mortorcycle::run(){
    cout << endl;
    cout << "The motorcycle's weight is " << weight << endl;
    cout << "The motorcycle's max speed is " << maxSpeed << endl;
    cout << "The motorcycle's speed is " << speed << endl;
}
void Mortorcycle::stop(){
    cout << "The motorcycle stops!" << endl;
}
int main(){
    cout <<"These are my vehicles:"<< endl;
    Bicycle b(15,25);
    b.height = 2;
    b.run();
    b.stop();
    Motorcar mc;
    mc.seatNum = 6;
    mc.run();
    mc.stop();
    Mortorcycle m(30,50);
    m.speed = 22;
    m.run();
    m.stop();

    return 0;
}