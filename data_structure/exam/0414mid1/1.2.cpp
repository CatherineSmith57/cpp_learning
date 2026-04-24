// and i decide to do it again

#include <iostream>
using namespace std;

template<class T>
struct Node
{
    T val;
    Node<T>* next;
    Node(T v):val(v),next(nullptr){}
};

template<class T>
struct Queue
{
    Node<T>* front;
    Node<T>* rear;
    int size;
    Queue():front(nullptr),rear(nullptr),size(0){}
    void enqueue(T v)
    {
        Node<T>* new_n = new Node<T>(v);
        if (size == 0)
        {
            front = new_n;
            rear = front;
            size++;
        }
        else{
            rear->next = new_n;
            rear = new_n;
            size++;
        }
    }
    void dequeue(){
        if (size == 0)
        {
            return;
        }
        Node<T>* t = front;
        front = front->next;
        delete t;
        size--;
    }
    bool isEmpty(){
        if (size == 0)
        {
            return 1;
        }
        else return 0;
    }
};


int main(){
    int n,half;
    cin >> n;
    if (n % 2 == 0)
    {
        half = n / 2;
    }
    else half = n / 2 +1;
    Queue<int>* above = new Queue<int>;
    Queue<int>* below = new Queue<int>;
    Queue<int>* res = new Queue<int>;
    for (int i = 1; i <= half; i++)
    {
        above->enqueue(i);
    }
    for (int i = half+1; i <= n; i++)
    {
        below->enqueue(i);
    }
    while (!below->isEmpty())
    {
        res->enqueue(above->front->val);
        res->enqueue(below->front->val);
        above->dequeue();
        below->dequeue();
    }
    while (!above->isEmpty())
    {
        res->enqueue(above->front->val);
        above->dequeue();
    }
    Node<int>* cur = res->front;
    while (cur != nullptr)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    
}