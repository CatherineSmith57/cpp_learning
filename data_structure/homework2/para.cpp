#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node
{
    char val;
    Node* next;
    Node* prev;
};

struct Stack
{
    int cap;
    Node* top;
    void pop();
    void push(char);
    void ini();
};

void Stack::pop(){    
    Node* t = top;
    top = top->prev;
    delete t;
    cap--;
}

void Stack::push(char nv){
    Node* new_node = new Node;
    new_node->val = nv;
    new_node->next = nullptr;
    new_node->prev = top;
    top = new_node;
    cap++;
}

void Stack::ini(){
    top = nullptr;
    cap = 0;
}

int main(){
    Stack* s = new Stack;
    s->ini();
    string str;
    cin >> str;
    for (int i = 0; i < str.length(); i++)
    {
        char v = str[i];
        switch (v)
        {
        case '(':
            s->push(v);
            break;
        case '[':
            s->push(v);
            break;
        case '{':
            s->push(v);
            break;
        case ')':
            if (s->top && s->top->val == '(')
                s->pop();
            else if (s->cap == 0)
            {
                cout << "No";
                return 0;
            }
            
            break;
        case ']':
            if (s->top && s->top->val == '[')
                s->pop();
            else if (s->cap == 0)
            {
                cout << "No";
                return 0;
            }
            break;
        case '}':
            if (s->top && s->top->val == '{')
                s->pop();
            else if (s->cap == 0)
            {
                cout << "No";
                return 0;
            }
            break;
        default:
            break;
        }
        
    }
    if (s->cap == 0)
        cout << "Yes";
    else cout << "No";
    delete s;
}