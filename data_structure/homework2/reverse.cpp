#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct Node
{
    int val;
    Node* next;
};

struct List
{
    int cap;
    Node* head;
    Node* tail;
    void build(int);
    void reverse();
    void print();
};

void List::build(int num){
    Node* new_node = new Node;
    new_node->val = num;
    new_node->next = nullptr;
    if (cap == 0)
    {
        head = new_node;
        tail = new_node;
        cap++;
        return;
    }
    tail->next = new_node;
    tail = new_node;
    cap++;
}

void List::reverse(){
    Node* prev = nullptr;
    Node* cur = head;
    Node* temp;
    for (int i = 0; i < cap; i++)
    {
        temp = cur->next;
        cur->next = prev;
        prev = cur;
        cur = temp;
        
    }
    head = prev;
}

void List::print(){
    Node* cur = head;
    for (int i = 0; i < cap; i++)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << endl;
}

int main(){
    string data;
    int num;
    List* myL = new List;
    myL->cap = 0;
    getline(cin,data);
    istringstream lin(data);
    while (lin >> num)
    {
        if (num == -1)
            break;
        myL->build(num);
    }
    //myL->print();
    myL->reverse();
    myL->print();
}
