#include <iostream>
using namespace std;

template <class T>
struct Node
{
    T data;
    //Node<T>* next;
    Node<T>* previ;
    Node<T> (){}
    Node<T> (T d):data(d),previ(nullptr) {}

};

template <class T>
struct stack
{
    int size;
    Node<T>* topp;
    stack<T>():size(0),topp(nullptr){}
    void ini(){
        size = 0;
        topp = nullptr;
    } 
    void pop(){
        if (size == 0)
        {
            cerr << "Error\n" ;
            return;
        }
        
        size--;
        Node<T>* temp = topp;
        topp = topp->previ;
        delete temp;
        temp = nullptr;
    }
    void push(T d){
        Node<T>* node = new Node<T>(d);
        node->previ = topp;
        topp = node;
        size++;
    }
    T top(){
        return topp->data;
    }
};


int main(){
    stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    cout << s.top() << endl;
    s.pop();
    s.pop();
    cout << s.top() << endl;
    s.pop();
    s.pop();
}