#include <iostream>
#include <stack> 
#include <vector>
#include <string>
using namespace std;

bool is_num(char c){
    return c >= '0' && c <= '9';
}

bool is_op(char c){
    return c == '+' || c == '-' || c == '/' || c == '*' ;
}

bool is_op(string c){
    return c == "+" || c == "-" || c == "*" || c == "/" ;
}

bool is_greater(string op1,string op2){
    return (op1 == "*" || op1 == "/" )&&(op2 == "-" || op2 == "+" ); 
}

bool match_dg(string op1,string op2){
    return ((op1 == "*" || op1 == "/" )&&(op2 == "*" || op2 == "/" )) || 
           ( (op1 == "+" || op1 == "-" )&&(op2 == "-" || op2 == "+" ));
}

vector<string> tokenize(string expr){
    int i = 0;
    int len = expr.length();
    vector<string> tks;
    while (i < len)
    {
        while (i < len && expr[i] == ' ')
        {
            i++;
        }
        if (is_num(expr[i]))
        {
            string num = "";
            do
            {
                num  += expr[i];
                i++;
            } while (i < len && is_num(expr[i]));
            tks.push_back(num);
        }
        else if (is_op(expr[i]))
        {
            // if (expr[i] == '-' && is_num(expr[i+1]))
            // {
            //     string num = "";
            //     num += expr[i];
            //     i++;
            //     do
            //     {
            //         num  += expr[i];
            //         i++;
            //     } while (is_num(expr[i]));
            //     tks.push_back(num);
            // }
            // else{
                tks.push_back(string(1,expr[i]));
                i++;
            //}
        }
        else {
            tks.push_back(string(1,expr[i]));
            i++;
        }
    }
    return tks;
}
vector<string> reverse_in_tokens(vector<string>& in_tokens){
    int len = in_tokens.size();
    vector<string> reversed;
    for (int i = len - 1; i >= 0; i--)
    {
        if (in_tokens[i] == "(")
        {
            reversed.push_back(")");
            
        }
        else if (in_tokens[i] == ")")
        {
            reversed.push_back("(");
        }
        else reversed.push_back(in_tokens[i]);
    }
    return reversed;
}
vector<string> in_to_post(vector<string>& tks){
    int i = 0;
    int len = tks.size();
    stack<string> op;
    vector<string> mj;
    //vector<string> mjj;
    
    while (i < len)
    {
        string cur = tks[i];
        if (cur == "(")
        {
            op.push(cur);
            i++;
        }
        else if (cur == ")")
        {
            cur = op.top();
            do
            {
                //cur = op.top();
                mj.push_back(cur);
                op.pop();
                cur = op.top();
            } while (cur != "(");
            op.pop();
            i++;
        }
        else if (is_op(cur))
        {
            if (op.empty() || op.top() == "(")
            {
                op.push(cur);
                i++;
            }
            else if (is_greater(cur,op.top()) || match_dg(cur,op.top()))
            {
                op.push(cur);
                i++;
            }
            else{
                string op2 = op.top();
                do
                {
                    
                    mj.push_back(op2);
                    op.pop();
                    if (op.empty())
                    {
                        break;
                    }
                    
                    op2 = op.top();
                } while (!is_greater(cur,op2));
                op.push(cur);
                i++;
                
            }
        }
        else{
            mj.push_back(cur);
            i++;
        }
        
    }

    while (!op.empty())
    {
        mj.push_back(op.top());
        op.pop();
    }
    


    return mj;
}
vector<string> reverse_tks(vector<string>& tks){
    int len = tks.size();
    vector<string> reversed;
    for (int i = len - 1; i >= 0; i--)
    {
        reversed.push_back(tks[i]);
    }
    return reversed;
}

void printvec(vector<string>& path){
    for (string i : path)
    {
        cout << i  << " ";
    }
    cout << endl;
}
int main(){
    string expr;
    getline(cin,expr);
    vector<string> in_tokens = tokenize(expr);      
    vector<string> reversed_tks = reverse_in_tokens(in_tokens);     //    printvec(reversed_tks);
    vector<string> in_to_post_tk = in_to_post(reversed_tks);        //printvec(in_to_post_tk);
    vector<string> pre_tok = reverse_tks(in_to_post_tk);
    printvec(pre_tok);
}