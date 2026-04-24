#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
using namespace std;

template <class Type>
struct Node
{
    Type val;
    Node* next;
    Node* prev;
};
template <class Type>
struct Stack
{
    int cap;
    Node<Type>* top;
    Stack ():cap(0),top(nullptr){};
    void pop();
    void push(Type);
};

template <class Type>
void Stack<Type>::pop(){  
    if(top == nullptr || cap <= 0) 
        return;
    Node<Type>* t = top;
    top = top->prev;
    delete t;
    cap--;
}
template <class Type>
void Stack<Type>::push(Type nv){
    Node<Type>* new_node = new Node<Type>;
    new_node->val = nv;
    new_node->next = nullptr;
    new_node->prev = top;
    top = new_node;
    cap++;
}

template <class Type>
void calcu(Stack<Type>*& oprand,char op){
    if (oprand->cap < 2)
        return;
    
    int right = oprand->top->val;
    oprand->pop();
    int left = oprand->top->val;
    oprand->pop();
    switch (op)
        {
        case '+':
            oprand->push(left + right);
            break;
        case '-':
            oprand->push(left - right);
            break;
        case '*':
            oprand->push(left * right);
            break;
        case '/':
            oprand->push(left / right);
            break;            
        default:
            return;
            break;
        }
}

bool is_op(char x)
{
    switch (x)
        {
        case '+':
            return 1;
            break;
        case '-':
            return 1;
            break;
        case '*':
            return 1;
            break;
        case '/':
            return 1;
            break;            
        default:
            return 0;
            break;
        }
    return 0;
}

int main(){
    ifstream fin("in.txt");
    string data;
    istringstream strin;
    Stack<int>* oprand = new Stack<int>;
    fin >> data;
    strin.str(data);
    while (getline(strin,data,','))
    {
        int num = 0;
        int len =   data.length();
        if (!is_op(data[0]) || len > 1)
        {
            int i = 0;
            if (is_op(data[0]))
            {
                for (i = 1; i < len; i++)
                {
                    num += (data[i] - '0')*pow(10.0,len - i - 1);
                }
                num = -num;
            }
            else 
                for (i = 0; i < len; i++)
                {
                    num += (data[i] - '0')*pow(10.0,len - i - 1);
                }
            oprand->push(num);
        }
        else {
            calcu(oprand,data[0]);
        }
        
    }
    cout << oprand->top->val;
    while (oprand->cap > 0) {
        oprand->pop();
    }
    delete oprand;
}