#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

bool is_num(char c){
    return c >= '0' && c <= '9';
}

bool is_op(char c){
    return c == '+' || c == '-' || c == '*' || c == '/' ;
}

bool is_op1_g_op2(char op1,char op2){
    return (op1 == '*' || op1 == '/') && ( op2 == '+' || op2 == '-') ;
}

bool is_brackets(char c){
    return c == '(' || c == ')';
}

vector<string> tokenize(string expr){
    int len = expr.length();
    int i = 0;
    vector<string> tokens;
    while (i < len)
    {
        if (is_op(expr[i]) || is_brackets(expr[i]))
        {
            tokens.push_back(string(1,expr[i]));
            i++;
        }
        else{
            string num = "";
            while (i < len && is_num(expr[i]))
            {
                num += expr[i];
                i++;
            }
            tokens.push_back(num);
        }
    }
    return tokens;
    
}

vector<string> mirror_raw(vector<string> tokens){
    int len = tokens.size();
    vector<string> mi;
    for (int i = len-1; i >= 0; i--)
    {
        if (tokens[i] == "(")
        {
            mi.push_back(")");
        }
        else if (tokens[i] == ")")
        {
            mi.push_back("(");
        }
        else mi.push_back(tokens[i]);
    }
    return mi;
}

stack<string> middle_to_post(vector<string> mirror){
    stack<string> postexpr;
    stack<char> op;
    for (string i : mirror)     // update automatically?
    {
        if (is_num(i[0]))
        {
            postexpr.push(i);
        }
        else{
            if (op.empty() 
                || op.top() == '(' 
                || is_op1_g_op2(i[0],op.top())
                || i == "(")
            {
                op.push(i[0]);
            }
            else if (i[0] == ')')
            {
                while (!op.empty() && op.top() != '(')
                {
                    postexpr.push(string(1,op.top()));
                    op.pop();
                }
                op.pop();
            }
            else{
                while (!op.empty() && op.top() != '(' && !is_op1_g_op2(i[0],op.top()))
                {
                    postexpr.push(string(1,op.top()));
                    op.pop();
                }
                op.push(i[0]);
            } 

        }
    }
    while (!op.empty())
    {
        postexpr.push(string(1,op.top()));
        op.pop();
    }
    return postexpr;
}

void show(stack<string> res){
    while (!res.empty())
    {
        cout << res.top() << " ";
        res.pop();
    }
    
}
// void show_vect(vector<string> v){
//     for (string i : v)
//     {
//         cout << i << " ";
//     }
//     cout << "\n";
// }
int main(){
    string expr;
    getline(cin,expr);
    vector<string> expr_tokens;
    vector<string> mirror;
    stack<string> res;

    expr_tokens = tokenize(expr);   //inspected
    //show_vect(expr_tokens);
    mirror = mirror_raw(expr_tokens);   //inspected
    //show_vect(mirror);
    res = middle_to_post(mirror);   
    //res = flip(res);
    show(res);
}