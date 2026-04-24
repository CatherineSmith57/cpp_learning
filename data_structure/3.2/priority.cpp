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
struct PrioQ
{
    Node<T>* front;
    Node<T>* rear;
    PrioQ():front(nullptr),rear(nullptr) {}
    T getfront(){
        return front->val;    //??
    }
    T getRear(){return rear->val; }
    void push(T v);
    void pop(){
        Node<T>* t = front;
        front = front->next;
        if (front != nullptr)      
            front->prev = nullptr;
        delete t;
    }
    void show(){
        Node<T>* cur = front;
        while (cur != nullptr)
        {
            cout << cur->val;
            cur = cur->prev;
        }
        
    }
};
template <class T>
void PrioQ<T>::push(T v){
    Node<T>* new_n = new Node<T>(v);
    if (!front)
    {
        front = new_n;
        rear = new_n;
        return;
    }
    if (v <= getfront())
    {
        new_n->next = front;
        front->prev = new_n;
        front = new_n;
    }
    else {
        Node<T>* cur = front;
        while (cur != nullptr)
        {
            if (cur && v > cur->val)
            {
                cur = cur->next;
            }
            else break;
        }
        if (cur)
        {
            new_n->prev = cur->prev;
            new_n->next = cur;
            return ;
        }
        
       
    }
    new_n->prev = rear;
    rear->next = new_n;
    rear = new_n;
}


int main(){
    int n;
    cin >> n;
    PrioQ<int>* q = new PrioQ<int>;
    for (int i = 0; i < n; i++)
    {
        int op;
        cin >> op;
        switch (op)
        {
        case 1:
            int v;
            cin >> v;
            q->push(v);
           
            break;
        case 2:
            cout << q->getfront() << endl;
            break;
        case 3:
            
            q->pop();

            break;
        default:
            break;
        }
    }
    
}