//the wrong version and it did nothing

#include <iostream>
using namespace std;

template <class T>
struct  Node
{
    T val;
    Node<T>* next;
    Node(): val(0),next(nullptr){}
    Node(T v): val(v),next(nullptr){}
};

template <class T>
struct Queue
{
    Node<T>* front;
    Node<T>* rear;
    int size;
    Queue():front(nullptr),rear(nullptr),size(0){}
    void enqueue(Node<T>* &new_n){
        if (size == 0)
        {
            
            front = new_n;
            rear = front;
            
        }
        else {
            rear->next = new_n;
            rear = new_n;
        }
        cout << rear->val << endl;
        size++;
    }
    void dequeue(){
        if (size == 0)
        {
            return;
        }
        size--;
        //cout << size << endl;
        Node<T>* temp = front;
        front = front->next;
        //cout << temp->val << endl;
        if (temp != nullptr)
            delete temp;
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
    Queue<int>* above = new Queue<int>;
    Queue<int>* below = new Queue<int>;
    Queue<int>* res = new Queue<int>;
    if (n %2 == 0)
    {
        half = n / 2;
    }
    else half = n/2 + 1;
    for (int i = 1; i <= half; i++)
    {
        Node<int>* new_n = new Node<int>(i);
        above->enqueue(new_n);
    }
    for (int i = half+1; i <= n; i++)
    {
        Node<int>* new_n = new Node<int>(i);
        below->enqueue(new_n);
    }
    while (!below->isEmpty())
    {
        res->enqueue(above->front);
        res->enqueue(below->front);
        above->dequeue();
        below->dequeue();
    }
    while (!above->isEmpty())
    {
        res->enqueue(above->front);
        above->dequeue();
    }
    Node<int>* cur = res->front;
    while (cur != nullptr)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    
}