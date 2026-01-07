#include <iostream>
#include <string>
#include "practise.h"
//匿名命名空间
//匿名命名空间内的变量 / 函数仅在当前编译单元（.cpp 文件）可见，无需指定命名空间名称即可直接访问
namespace {
    std::string Date_of_Dongzhing;
    std::string mood[20251221*2];
    
}
int main(){
    Date_of_Dongzhing = "2025_12_21";
    std::cout << Date_of_Dongzhing << std::endl;
    int casualNum;
    long long num;
    std::cin >> casualNum;
    num = casualNum  % 2025;
    for (int i = 0; i < casualNum; i++)
    {
        mood[i] = (num & 1) ? "Relaxed" : "Mysterious";
    }
    int j = 0;
    for (auto i : mood)
    {
       // if (i != " ")
        
        if (j  > casualNum-1)
        
        
        {
            break;
        }
        ++j;
       std:: cout << i << std::endl;
    }
    test();
    //std::cout << mood;
}