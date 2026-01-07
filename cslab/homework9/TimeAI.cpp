#include "Time.h"
#include <iostream>
using namespace std;

int main() {
    // 测试 cout << ++t6;
    Time t6(23, 59, 59);
    //cout << "++t6 的结果：" <<  << endl; // 预期输出 00:00:00
    ++t6;
    // 测试 cout << t6++;
    Time t7(0, 0, 0);
    //cout << "t7++ 的结果：" << t7++ << endl; // 预期输出 00:00:00
    cout << "t7 自增后：" << t7 << endl;     // 预期输出 00:00:01

    // 测试链式操作
    Time t8(10, 20, 30);
    //cout << "链式操作：" << ++t8 << " | " << --t8 << endl; // 10:20:31 | 10:20:30

    return 0;
}