#include <iostream>
#include <string>
using namespace std;

template <class T>
struct Node
{
    T val;
    Node<T>* next;
    Node<T>* prev;
    Node(T v):val(v),next(nullptr),prev(nullptr){}
};

template <class T>
struct Stack
{
    Node<T>* top;
    Stack():top(nullptr){}
    T getTop(){
        return top->val;    //??
    }
    void push(T v);
    void pop(){
        Node<T>* t = top;
        top = top->prev;
        if (top != nullptr)      
            top->next = nullptr;
        delete t;
    }
    void show(){
        Node<T>* cur = top;
        while (cur != nullptr)
        {
            cout << cur->val;
            cur = cur->prev;
        }
        
    }
};
template <class T>
void Stack<T>::push(T v){
    Node<T>* new_n = new Node<T>(v);
    if (!top)
    {
        top = new_n;
        return;
    }
    top->next = new_n;
    new_n->prev = top;
    top = new_n;
}

int main(){
    int d,r;
    Stack<char>* s = new Stack<char>();
    cin >> d >> r;
    if (d == 0)     // woc! it really is!
    {
        cout << 0;
        return 1;
    }
    
    int x = 0;
    while (d > 0)
    {
        x = d%r;
        if (x > 9)
        {
            x-=10;
            s->push(x+'A');
        }
        else 
            s->push(x+'0');
        d/=r;
    }
    s->show();
    delete s;
}