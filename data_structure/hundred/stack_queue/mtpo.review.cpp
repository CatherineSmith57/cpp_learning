#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

bool is_op(char c){
    return c == '+' || c == '-' || c == '*' || c == '/' ;
}

bool is_brackets(char c){
    return c == '(' || c == ')';
}

bool is_num(char c){
    return c >= '0' && c <= '9';
}

bool is_greater(char op2,char op1){
    return (op2 == '*' || op2 == '/') && ( op1 == '+' || op1 == '-');
}

vector<string> tokenize(string raws){
    int len = raws.length();
    //bool is_num = 1;
    stack<char> op;
    stack<string> mj;
    
    int i = 0;
    while (i < len)    
    {
        char cur = raws[i];
        if (cur == '(')
        {
            op.push(cur);
            i++;
        }
        else if (cur == ')')
        {
            while (op.top() != '(')
            {
                //string ops = op.top() + "";
                mj.push(string(1,op.top()));
                op.pop();
            }
            op.pop();
            i++;
        }
        else if (is_op(cur))
        {

            if (op.empty() || op.top() == '(')
            {
                op.push(cur);
                i++;
                continue;
            }
            
            char op1 = op.top();
            char op2 = cur;
            if (is_greater(op2,op1))
            {
                op.push(op2);
                i++;
            }
            else{
                while (!is_greater(op2,op1))
                {
                    mj.push(string(1,op1));
                    op.pop();
                    op1 = op.top();
                }
                op.push(op2);
                i++;
            }
        }
        else{
            string num = "";
            while (is_num(raws[i]))
            {
                num += raws[i];
                i++;
            }
           // int n = stoi(num);
            mj.push(num);
        }
    }
    while (!op.empty())
    {
        char cur = op.top();
        mj.push(string(1,cur));
        op.pop();
    }
    
    vector<string> post;
    while (!mj.empty())
    {
        post.push_back(mj.top());
        mj.pop();
    }
    return post;
}
template <class T>
void ni_printvec(vector<T> toks){
    int i = toks.size() - 1;
    while (i >= 0)
    {
        cout << toks[i] << " ";
        i--;
    }
    
}

int main(){
    string expr;
    getline(cin,expr);
    vector<string> toks = tokenize(expr);
    ni_printvec(toks);
}