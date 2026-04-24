#include <iostream>
#include <string>
#include "stack.h"
using namespace std;

int main(){
    string input;
    string pcsd = "";
    Stack op;
    Stack opran;
    Stack res;
    cin >> input;
    int len = input.length();
    for (int i = 0; i < len; i++)
    {
        char c = input[i];
        switch (c)
        {
        case '+':       //1
        case '-':
            if (!op.top || op.top->lev == 3)
            {
                op.push(c);
            }
            else {
                while (op.top->lev >= 1 && op.top->lev < 3)
                {
                    opran.push(op.top->val);
                    op.pop();
                }
            }
            opran.push('#');
            break;
            
        case '*':       //2
        case '/':
            if (!op.top || op.top->lev == 3 || op.top->lev == 1)
            {
                op.push(c);
            }
            else {
                while (op.top->lev == 2 || op.top->lev != 3)
                {
                    opran.push(op.top->val);
                    op.pop();
                }
            }
            opran.push('#');
            break;
        case '(':       //3
            op.push(c);
            opran.push('#');
            break;
        case ')':       //3
            op.push(c);
            opran.push('#');
            break;
        default:
            opran.push(c);
            break;
        }
    }
    while (!op.isEmpty())
    {
        opran.push(op.top->val);
        op.pop();
    }
    while (!opran.isEmpty())
    {
        res.push(opran.top->val);
        opran.pop();
    }
    while (!res.isEmpty())
    {
        if (res.top->val == '#')
        {
            cout << " ";
        }
        else cout << opran.top->val;
    }
    
}