#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;


int what_result(string expr1,string expr2){

}

int main(){
    ifstream fin("in.txt");
    ofstream fout("out.txt");
    int n;
    fin >> n;
    fin.ignore();
    string expr1,expr2;
    for (int i = 1; i <= n; i++)
    {
        getline(cin,expr1);
        getline(cin,expr2);

        bool c1 = 0;
        if (!is_valid(expr1))
        {
            fout << "测试用例" << i << "：表达式1无效！" ;
            c1 = 1;
        }
        if (!is_valid(expr2))
        {
            fout << "测试用例" << i << "：表达式2无效！" ;
            c1 = 1;
        }                    //一位数字或单个大小写区别的字母
        if (c1)
        {
            fout << endl;
            continue;           // 直接i++？？
        }
        
        c1 = 0;
        if (div_zero(expr1))
        {
            fout << "测试用例" << i << "：表达式1除0出错！" << endl;
            c1 = 1;
        }
        if (div_zero(expr2))
        {
            fout << "测试用例" << i << "：表达式2除0出错！" << endl;
            c1 = 1;
        }                    //一位数字或单个大小写区别的字母
        if (c1)
        {
            fout << endl;
            continue;           // 直接i++？？
        }

        int res = what_result(expr1,expr2);

        switch (res)
        {
        case 0:
            fout << "测试用例" << i << "：TRUE" << endl;
            break;
        case 1:
            fout << "测试用例" << i << "：FALSE" << endl;
            break;
        case 2:
            fout << "测试用例" << i << "：表达式1无效！" << endl;
            break;
        case 3:
            fout << "测试用例" << i << "：表达式1除0出错！" << endl;
            break;
        default:
            break;
        }
        
    }
    
}
/*测试用例1：TRUE

测试用例2：FALSE

测试用例3：表达式1无效！

测试用例4：表达式1除0出错！*/