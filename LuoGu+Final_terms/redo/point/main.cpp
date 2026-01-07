// main.cpp 由于希冀后端测试平台的预期输出显示逻辑有别于本地IDE，所以部分显示代码或循环逻辑被注释掉。在本地调试时，可以放出被注释部分，便于循环调试
#include <iostream>//引入iostream头文件
#include "Point.h"//引入题目自定义的Point.h声明文件
//因不同IDE的编译器环境差异，可考虑使用下列2种调试语句，解决编译器告警或报错问题
//g++ -std=c++11 main.cpp Shape.cpp -o main
//#pragma GCC diagnostic error "-std=c++11"
//由于希冀采用UTF-8编码，如果下载参考源代码到本地后出现中文显示乱码，可以用textbook另存一遍工程文件，在另存时选择ANSI编码。
//请务必注意，由于输出包含"Value:"作为提示,因此提供Point.cpp中用作实现显示输出的语句，请在编写Point.cpp时采用下列代码逻辑进行输出显示：
//void point::display() const {
//std::cout << "Value: " << value << std::endl;
//}
int main() {
    int initialValue;//由于希冀平台预期输出需要多组数据，因此不采用填空题设置初始值为1的逻辑，而是改为手动键入
    //std::cout << "请输入初始值: ";
    std::cin >> initialValue;

    point myPoint(initialValue);

    char operation;
    //char continueFlag;

    //do {
        //std::cout << "请输入操作 (a: 加, s: 减): ";
        std::cin >> operation;

        if (operation == 'a') {
            //std::cout << "前缀递增后结果：" << std::endl;
            (++myPoint).display();

            //std::cout << "后缀递增后结果：" << std::endl;
            myPoint++;
            myPoint.display();
        } else if (operation == 's') {
           // std::cout << "前缀递减后结果：" << std::endl;
            (--myPoint).display();

           // std::cout << "后缀递减后结果：" << std::endl;
            myPoint--;
            myPoint.display();
        } else {
            std::cout << "无效的操作" << std::endl;
        }

        //std::cout << "是否继续? (y: 是, n: 否): ";
        //std::cin >> continueFlag;

    //} while (continueFlag == 'y');不再采用循环逻辑，以严格匹配希冀平台期望输出的显示逻辑

    return 0;
}