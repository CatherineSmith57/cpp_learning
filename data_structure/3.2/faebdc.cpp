#include <iostream>
using namespace std;
struct Node {
    int val;
    Node* next;
    Node* prev;
    Node() : next(nullptr) { }
    Node(int val) : val(val), next(nullptr) { }
};

struct List {       // with head
    Node* head;
    Node* tail;
    int n;
    List(int num): head(nullptr),tail(nullptr) ,n(num){}
    void add(int val) { //which is reversed
        Node* new_node = new Node;
        new_node->val = val;
        if (!head)
        {
            head = new_node;
            head->next = nullptr;
            head->prev = nullptr;
            tail = head;
        }
        else{
            new_node->next = head;
            head->prev = new_node;
            new_node->prev = nullptr;
            head = new_node;
        }
    }
    void replace(){
        Node* p1 = tail->prev;
        Node* p2 = tail;
        if (!p1)
        {
            return;
        }
        p1->next = nullptr;
        tail = p1;
        p2->next = head;
        head->prev = p2;
        p2->prev = nullptr;
        head = p2;
    }
    void show(){
        Node* cur = head;
        while (cur != nullptr)
        {
            cout << cur->val << " ";
            cur = cur ->next;
        }
        
    }
};
int main(){
    int n;
    cin >> n;
    List qu(n);
    for (int i = n; i >= 1; i--)
    {
        qu.add(i);
        qu.replace();
    }
    qu.show();
}