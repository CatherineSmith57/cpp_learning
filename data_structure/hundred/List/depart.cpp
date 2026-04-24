#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node() : next(nullptr) { }
    Node(int val) : val(val), next(nullptr) { }
};

struct List {
    Node* head;
    Node* tail;
    int cap;
    List() {
        head = new Node(-1);
        tail = head;
    }
    void add(int val) { //which is reversed // with head
        Node* new_node = new Node(val);
        if (!head->next)
        {
            head->next = new_node;
            tail = new_node;
            tail->next = nullptr;
        }
        else{
            tail->next = new_node;
            new_node->next = nullptr;
            tail = new_node;
        }
        cap++;
        
    }
    void change(){
        if (cap < 3)
        {
            return;
        }
        Node* cur = head->next;
        Node* cur1 = cur->next;
        for (int i = 1; i < cap; i+=2)
        {
            
            cur->next = cur1->next;
            cur1->next = nullptr;
            tail->next = cur1;
            tail = cur1;
            // next
            cur = cur->next;
            cur1 = cur->next;
            //print();
        }
        
    }
    void print(){
        Node* cur = head->next;
        while (cur != nullptr)
        {
            cout << cur->val << " ";
            cur = cur->next;
        }
        cout << endl;
    }
};

int main() {
    int n;
    List* L = new List;
    L->cap = 0;
    while (cin >> n && n != -1)
    {
        L->add(n);
    }
    //cout << L->cap << endl;
    L->change();
    L->print();
    return 0;
}