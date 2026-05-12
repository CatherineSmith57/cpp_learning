#include <iostream>
#include <string>
#include <sstream>
using namespace std;

template<class T>
struct Node
{
    T data;
    Node<T>* prev;
    Node<T>():data(T()),prev(nullptr){}
    Node<T>(T v):data(v),prev(nullptr){}
};


template<class T>
struct stack
{
    Node<T>* topptr;
    int depth;
    stack<T>():topptr(nullptr),depth(0){}
    T top(){
        return topptr->data;
    }
    void push(T v){
        Node<T>* nn = new Node<T>(v);
        if (!topptr)
        {
            topptr = nn;
        }
        else{
            nn->prev = topptr;
            topptr = nn;
        }
        depth++;
    }
    void pop(){
        if (!topptr)
        {
            return ;
        }
        Node<T>* t = topptr;
        topptr = topptr->prev;
        delete t;
        depth--;
    }
    bool empty(){ return topptr == nullptr; }
};

bool is_num(char c){
    return c >= '0' && c <= '9';
}
bool is_brackets(char c){
    return c == '(' || c == ')';
}
bool is_mul_div(char c){
    return c == '*' || c == '/';
}
bool is_add_sub(char c){
    return c == '+' || c == '-';
}
bool is_op1_g_op2(char op1,char op2){
    return is_mul_div(op1) && is_add_sub(op2);
}

int parse_to_num(string raw_str){           // num can be negtive
    int len = raw_str.length();
    int sum = 0;
    int start = 0;
    if (raw_str[0] == '-')
    {
        start = 1;
    }
    
    for (int i = start; i < len; i++)
    {
        sum = sum*10 + ( raw_str[i] - '0');
    }
    if (start)
    {
        return -sum;
    }
    
    return sum;
}

int cal(int num1,int num2,char op){
    switch (op)
    {
    case '+':
        return num1 + num2;
        break;
    case '-':
        return num1 - num2;
    case '*':
        return num1 * num2;
    case '/':
        
        return num1 / num2;
    default:
        break;
    }
    return 0;
}

bool is_op(string s){
    return s[0] == '+' || s[0] == '-' || s[0] == '*' || s[0] == '/';
}

int main(){
    string lin;
    getline(cin,lin);
    istringstream strin(lin);
    string raw_Op;
    stack<string>* res = new stack<string>();
    while (strin >> raw_Op)
    {
        if (is_op(raw_Op))
        {
            int num1,num2; char opv = raw_Op[0];
            num2 = parse_to_num(res->top());
            res->pop();
            num1 = parse_to_num(res->top());
            res->pop();
            res->push(to_string(cal(num1,num2,opv)));
        }
        else res->push(raw_Op);
        
    }
    cout << res->top();
    return 0;
}