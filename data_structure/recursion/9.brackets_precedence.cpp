#include <iostream>
#include <string>
using namespace std;

int depth;
struct Node
{
    char val;
    Node* prev;
    Node(char v):val(v),prev(nullptr) {}
    Node():val(char()),prev(nullptr) {}
};

struct Stack
{
    Node* top_ptr;
    Stack():top_ptr(nullptr){}
    char top(){
        return top_ptr->val;
    }
    void push(char v){
        Node* new_N = new Node(v);
        if (!top_ptr)
        {
            top_ptr = new_N;
        }
        else{
            new_N->prev = top_ptr;
            top_ptr = new_N;

        }
    }
    void pop(){
        if (!top_ptr)
        {
           return;
        }
        Node* t = top_ptr;
        top_ptr = top_ptr->prev;
        delete t;
    }
    bool empty(){
        return (top_ptr == nullptr);
    }
};

/*
() 计 1 层

[] 计 2 层

{} 计 3 层*/

bool cal_depth(string str){
    int len = str.length();
    Stack* st = new Stack();
    int pair = 1;
    for (int i = 0; i < len; i++)
    {
        char c = str[i];
        switch (c)
        {
        case '(':
        case '[':
        case '{': 
            st->push(c); 
            pair++;
            break;
        case ')':
            if (!st->empty() && st->top() == '(')
            {
                
                st->pop();
                if (!st->empty() || pair > 1)
                {
                    depth += 1;
                }
                else if (depth <= 1)
                {
                    depth = 1;
                }
                if (st->empty())
                {
                    pair = 0;
                }
            }
            else return 0;
            break;
        case ']':
            if (!st->empty() && st->top() == '[')
            {
                st->pop();
                if (!st->empty() || pair > 1)
                {
                    depth += 2;
                }
                else if (depth <= 2)
                {
                    depth = 2;
                }
                if (st->empty())
                {
                    pair = 0;
                }
            }
            else return 0;

            break;
        case '}':
            if (!st->empty() && st->top() == '{')
            {
                st->pop();
                if (!st->empty() || pair > 1)
                {
                    depth += 3;
                }
                else if (depth <= 3)
                {
                    depth = 3;
                }
                if (st->empty())
                {
                    pair = 0;
                }
            }
            else return 0;
            break;
        default:
            break;
        }
    }
    return 1;
}

int main(){
    string input;
    getline(cin,input);
    if (input == "")
    {
        cout << 0;
        return 0;
    }
    if (cal_depth(input))
    {
        cout << depth;
        return 0;
    }
    else {
        cout << -999;
        return 0;
    }
}