#include <iostream>
#include <stack>
#include <string>
#include<sstream>
using namespace std;

bool is_num(char c){
    return ( c >= '0' && c <= '9' );
}

bool is_brackets(char c){
    return (c == '(' || c == ')');
}



bool is_mul_div(char c){
    return (c == '*' || c == '/');
}

bool is_add_sub(char c){
    return (c == '+' || c == '-');
}

bool is_op1_g_op2(char op1,char op2){
    if (is_mul_div(op1) && is_add_sub(op2))
    {
        return true;
    }
    else return false;
}

int main(){
    stack<string> res;
    stack<char> op;
    string midstr,parsed,num = "";
    cin >> midstr;
    for (int i = 0; i < midstr.length(); i++)
    {
        int j = i;
        if (is_num(midstr[j]))
        {
            while(is_num(midstr[j]))
            {
                num += midstr[j];
                j++;
            }
            i = j-1;    //
        }
        if (num != "")
        {
            res.push(num);
            num = "";
        }
        else{
            char c = midstr[i];
            if (c == ')')                   // case ')' , pop till '('
            {
                while (!op.empty() && op.top() != '(')
                {
                    string temp;
                    temp = op.top();
                    op.pop();
                    res.push(temp);
                }
                op.pop();
            }
            else if (c == '(')                      // case '(' , push
            {
                op.push(c);
            }
            else if (op.empty() || is_brackets(op.top()) || (is_op1_g_op2(c,op.top())))
            {
                // case : valid push
                op.push(c);
            }
            else{
                while (!op.empty() &&  !is_brackets(op.top()) && !is_op1_g_op2(c,op.top()))   //wrong
                {
                    string temp;
                    temp = op.top();
                    op.pop();
                    res.push(temp);
                }
                op.push(c);
            }
            
        }
    }
    stack<string> res2;
    while (!op.empty())
    {
        string t;
        t = op.top();
        res.push(t);
        op.pop();
    }
    
    while (!res.empty())
    {
        res2.push(res.top());
        res.pop();
    }
    while (!res2.empty())
    {
        cout << res2.top() << " ";
        res2.pop();
    }
    return 0;
}