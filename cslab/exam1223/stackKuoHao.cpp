#include <iostream>
#include <stack>
#include <cstring>
using namespace std;
bool isBalanced(char expr[])
{
    // 请编程完成函数体代码
    stack<char> volume;
    int small = 0,middle = 0,large = 0;
    for (size_t i = 0; i < strlen(expr) ; i++)
    {
        char c = expr[i];
        switch (c)
        {
            case '{':
                volume.push(c);
                large ++;
                if (small || middle)
                {
                    return 0 ;
                }
                
            break;
            case '[':
                volume.push(c);
                middle ++;
                if (small)
                {
                    return 0 ;
                }
            break;
            case '(':
                volume.push(c);
                small ++;
            break;            
            case ')':
            
                if (!volume.empty())
                {
                    char c2 = volume.top();
                    volume.pop();
                    small--;
                    if (c2 != '(')
                        return 0;
                    
                } 
                else return 0;
            break;
                
            
            case ']':
            
                if (!volume.empty())
                {
                    char c2 = volume.top();
                volume.pop();
                middle--;
                if (c2 != '[')
                    return 0;
                break;
                }
                else return 0;
            break;    
                
            case '}':
            
                if (!volume.empty())
                {
                    char c2 = volume.top();
                volume.pop();
                large--;
                if (c2 != '{')
                    return 0;
                break;
                }
                else return 0;
                
            break;   
            default:
                break;
        }
    }
    if (volume.empty())
    {
        return 1;
    }
    return 0;
    
}
// 在main函数中输入表达式，调用isBalanced函数，输出判断结果
int main()
{
    char expr1[100];
    cin >> expr1;
    cout << (isBalanced(expr1) ? "Balanced" : "Not Balanced") << endl; // 应输出判断结果
}