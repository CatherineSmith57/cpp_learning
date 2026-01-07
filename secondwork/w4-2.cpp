#include <iostream>
using namespace std;

class CPU {
    public:
    void show(){
        cout << "CPU's core is intel core ultra9" << endl;
    } 
};
class RAM {
    public:
    void show(){
        cout << "RAM's size is 16GB" << endl;
    } 
};
class CDROM {
    public:
    void show(){
        cout << "CDROM's speed is 48X" << endl;
    } 
};
class Computer
{
    public:
        Computer(); //构造函数
        ~Computer(); //析构函数
        void run(); //成员函数run
        void stop(); //成员函数stop
    private:
        CPU cpu;
        RAM ram;
        CDROM cdrom;
};

Computer::Computer() //构造函数定义
{
    cout << "Computer object is being created." << endl;
}

Computer::~Computer() //析构函数定义
{
   cout << "Computer object is being destroyed." << endl;
}

int main(){
    Computer myPC;
    myPC.run();
    myPC.stop();
    Computer Apc(myPC);
    Apc.run();
    Apc.stop();
    return 0;
}
void Computer::run()
{
    cout << "Computer is running." << endl;
    cpu.show();
    ram.show();
    cdrom.show();
}
void Computer::stop()
{
    cout << "Computer has stopped." << endl;
}