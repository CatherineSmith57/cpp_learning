#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node{
    int val;
    Node* next;
};

struct List{
    Node* head;
    Node* tail;
    int cap;
    void printdt(); // list with head
    void printnt(); // list without head
    void createl(int n);
    void insertk(int k,int num);
    void deletek(int k);
    void build(int num);
    void findk(int);
    void just_once();
};

void List::createl(int n){
    head = new Node;
    head->val = 0;
    Node* prev;
    for (int i = 1; i <= n; i++)
    {
        Node* new_node = new Node;
        new_node->val = i;
        if (i == 1)
        {
            this->head->next = new_node;
            new_node->next = nullptr;
        }
        else{
            prev->next = new_node;
            new_node->next = nullptr;
        }
        prev = new_node;
    }
    cap = n;
}

void List::insertk(int k,int num){
    Node* new_node = new Node;
    Node* cur = this->head->next;
    Node* prev = head;
    new_node->val = num;
    --k;
    while (k > 0)
    {
        prev = cur;
        cur = cur->next;
        --k;
    }
    prev->next = new_node;
    new_node->next = cur;
    cap++;
}

void List::deletek(int k){
    Node* cur = this->head->next;
    Node* prev = head;
    Node* temp;
    --k;
    while (k > 0)
    {
        prev = cur;
        cur = cur->next;
        --k;
    }
    prev->next = cur->next;
    temp = cur;
    delete temp;
    cap--;
}
void List::printdt(){
    if (cap == 0)
    {
        cout << "EMPTY" << '\n';
        return;
    }
    
    Node* cur = this->head->next;
    for (int i = 0; i < cap; i++)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << '\n';
}

void List::build(int num){
    Node* new_node = new Node;
    new_node->val = num;
    new_node->next = nullptr;
    if (cap == 0)
    {
        head = new_node;
        tail = new_node;
        cap++;
        // cout <<cap << endl;
        return;
    }
    tail->next = new_node;
    tail = new_node;
    cap++;
    // cout <<cap << endl;
}

void List::findk(int k){
    if (k > cap)
    {
        cout << -1;
        return;
    }
    
    Node* p1 = head;
    Node* p2 = p1; 
    for (int i = 0; i < k; i++)
    {
        p2 = p2->next;
    }
    while (p2 != nullptr)
    {
        p1 = p1->next;
        p2 = p2->next;
    }
    
    cout << p1->val;
}

void List::just_once(){
    int prev_num = -1;
    Node* cur = head;
    Node* prev;
    int cnt = 0;
    while(cur != nullptr)
    {
        if (cur->val == prev_num)
        {
            Node* temp = cur;
            prev->next = cur->next;
            cur = cur->next;
            delete temp;
            cnt++;
        }
        else{
            prev_num = cur->val;
            prev = cur;
            cur = cur->next;
        }
    }
    cap -= cnt;
}

void List::printnt(){
    Node* cur = head;
    for (int i = 0; i < cap; i++)
    {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << '\n';
}

int main(){
    int k , num;
    string data;
    istringstream lin;
    List* myL = new List;
    myL->cap = 0;
    //cin >> k;
    //cin.ignore();
    getline(cin,data);
    lin.str(data);
    while (lin >> num)
    {
        if (num == -1)
            break;
        myL->build(num);
    }
    myL->just_once();
    myL->printnt();
}