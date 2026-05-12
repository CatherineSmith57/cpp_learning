#include <iostream>
#include <stack>
#include <vector>
#include <string>
using namespace std;

bool is_num(char c){
    return c >= '0' && c <= '9';
}
bool is_operator(const string& s){
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int priority(const string& s){
    if (s == "+" || s == "-") return 1;
    if (s == "*" || s == "/") return 2;
    return 0;
}

vector<string> tokenize(const string& expr){
    vector<string> tokens;
    int len = expr.length();
    for (int i = 0; i < len; i++)
    {
        if (expr[i] == ' ')
        {
            continue;
        }
        if (is_num(expr[i]))
        {
            string num;
            while (i < len && is_num(expr[i]))
            {
                num += expr[i];
                i++;
            }
            tokens.push_back(num);
            i--;
        }

        else
        {
            tokens.push_back(string(1, expr[i]));
        }
    }
    return tokens;
}

vector<string> reverse_and_swap(const vector<string>& tokens){
    vector<string> rev;
    for (int i = (int)tokens.size() - 1; i >= 0; i--)
    {
        if (tokens[i] == "(") rev.push_back(")");
        else if (tokens[i] == ")") rev.push_back("(");
        else rev.push_back(tokens[i]);
    }
    return rev;
}

vector<string> infix_to_postfix(const vector<string>& tokens){
    vector<string> postfix;
    stack<string> op;
    for (int i = 0; i < (int)tokens.size(); i++)
    {
        string cur = tokens[i];
        if (!cur.empty() && is_num(cur[0]) && (cur.size() > 1 || is_num(cur[0])))
        {
            postfix.push_back(cur);
        }
        else if (cur == "(")
        {
            op.push(cur);
        }
        else if (cur == ")")
        {
            while (!op.empty() && op.top() != "(")
            {
                postfix.push_back(op.top());
                op.pop();
            }
            if (!op.empty())
            {
                op.pop();
            }
        }
        else
        {
            while (!op.empty() && op.top() != "(" && priority(op.top()) > priority(cur))
            {
                postfix.push_back(op.top());
                op.pop();
            }
            op.push(cur);
        }
    }
    while (!op.empty())
    {
        postfix.push_back(op.top());
        op.pop();
    }
    return postfix;
}

vector<string> reverse_tokens(const vector<string>& tokens){
    vector<string> res;
    for (int i = (int)tokens.size() - 1; i >= 0; i--)
    {
        res.push_back(tokens[i]);
    }
    return res;
}

int main(){
    string expr;
    getline(cin, expr);

    vector<string> infix = tokenize(expr);
    vector<string> reversed_infix = reverse_and_swap(infix);
    vector<string> postfix = infix_to_postfix(reversed_infix);
    vector<string> prefix = reverse_tokens(postfix);

    for (int i = 0; i < (int)prefix.size(); i++)
    {
        if (i) cout << " ";
        cout << prefix[i];
    }
}
