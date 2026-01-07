#include <iostream>
using namespace std;

class CPU
    {
        public:
            CPU(){}; // 默认构造函数
            ~CPU(){}; // 默认析构函数
            enum CPU_Rank {P1=1,P2,P3,P4,P5,P6,P7}; //枚举类型 CPU_Rank
            CPU_Rank rank; //rank是对象吗
            int frequency; //频率
            double voltage; //电压
            void run(); //成员函数run
            void stop(); //成员函数stop
    };
    
int main(){
    //声明一个cpu对象
    CPU cpu;
    cpu.rank = CPU::P1;
    cpu.frequency = 3200;
    cpu.voltage = 1.2;
    cpu.run();
    cpu.stop();
    return 0;
    
}
void CPU::run()
    {
        cout << "CPU is running at frequency " << frequency
            << " MHz with voltage " << voltage << " V." << endl;
    }
void CPU::stop()
    {
        cout << "CPU has stopped." << endl;
    }