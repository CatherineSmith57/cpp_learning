#include <iostream>
#include <stack>
using namespace std;

struct Node
{
    int val;
    Node* next;
    Node(int v):val(v),next(nullptr){}
    Node():val(0),next(nullptr){}
};

struct List
{
    Node* head;
    Node* tail;
    int size;
    List():head(nullptr),tail(nullptr),size(0) {}
    void add_v(int v){
        Node* new_N = new Node(v);
        if (!size)
        {
            head = new_N;
            tail = new_N;
            size++;
        }
        else{
            tail->next = new_N;
            tail = new_N;
            size++;
        }
    }
};

stack<int> maxsk;
stack<int> minsk;

int maxNode(List* p){
    if (!p->head)
    {
        return 0;
    }
    if (maxsk.empty())
    {
        maxsk.push(p->head->val);
        p->head = p->head->next;
        maxNode(p);
    }
    else{
        if (maxsk.top() <= p->head->val)
        {
            maxsk.push(p->head->val);
        }
        p->head = p->head->next;
        maxNode(p);
    }
    return maxsk.top();
}

int minNode(List* p){
    if (!p->head)
    {
        return 0;
    }
    if (minsk.empty())
    {
        minsk.push(p->head->val);
        p->head = p->head->next;
        minNode(p);
    }
    else{
        if (minsk.top() >= p->head->val)
        {
            minsk.push(p->head->val);
        }
        p->head = p->head->next;
        minNode(p);
    }
    return minsk.top();
}

int main(){
    int n;
    cin >> n;
    int x;
    List* p = new List();
    List* p2 = new List();
    for (int i = 0; i < n; i++)
    {
        cin >> x;
        p->add_v(x);
        p2->add_v(x);
    }

    int maxv = maxNode(p);
    int minv = minNode(p2);
    cout << maxv << endl << minv;
}
