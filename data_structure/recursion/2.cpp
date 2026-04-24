#include <iostream>
using namespace std;

struct Node
{
    int val;
    Node* next;
    Node(){}
    Node(int v):val(v),next(nullptr){}
};

struct List     //without head
{
    Node* head;
    Node* tail;
    int cap;
    List():head(nullptr),tail(nullptr), cap(0) {}
    bool isEmpty(){return (!cap);}
    void push(int v){
        Node* n = new Node(v);
        if (isEmpty())
        {
            head = n;
            tail = n;
        }
        else{
            tail->next = n;
            tail = n;
        }
        cap++;
    }
    void print(){
        Node* cur = head;
        while (cur != nullptr)
        {
            cout << cur->val << " ";
            cur = cur->next;
        }
        
    }
};
void delx(List*& li,int& x){
    Node* cur = li->head;
    Node* prev = nullptr;
    while (cur != nullptr)
    {
        if (cur->val == x)
        {
            Node* temp;
            if (!prev)
            {
                temp = cur;
                cur = cur->next;
                li->head = cur;
                delete temp;
                li->cap--;
            }
            else{
                temp = cur;
                prev->next = cur->next;
                delete temp;
                li->cap--;
            }
            delx(li,x);
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    
}
int main(){
    int n,x;
    List* li = new List;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        li->push(num);
    }
    cin >> x;
    
    //li->print();
    delx(li,x);
    if (li->isEmpty())
    {
        cout << -1;
        return 1;
    }
    li->print();
}