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
    int n;
    List() {
        head = new Node(-1);
        tail = head;
    }
    void add(int val) { //which is reversed
        Node* new_node = new Node;
        new_node->val = val;
        if (!head->next)
        {
            head->next = new_node;
            tail = new_node;
            tail->next = nullptr;
        }
        else{
            Node* temp = head->next;
            new_node->next = temp;
            head->next = new_node;
        }
        
        
    }
    void build(vector<int>& a) {
        n = a.size();
        for (auto val : a) {
            add(val);
        }
    }
    void reversePrint() {
        Node* cur = head->next;
        while (cur)
        {
            cout << cur->val << " ";
            cur = cur->next;
        }
        cout << endl;

    }
};

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    List list;
    list.build(a);
    list.reversePrint();
    return 0;
}