#include<iostream>
using namespace std;

struct Node{
    int id;
    Node *next;
};

Node* mkCircle_del(int n, int m){
    Node *temp;
    Node *pn;
    for (int i = n; i >= 1; i--)
    {
        Node *p = new Node;
        p->id = i;
        if(i == n){
            p->next = nullptr;
            pn = p;
            temp = p;
        }
        else p->next = temp;
        temp = p;
        
    }
    pn->next = temp; // temp = no.1 & mk circle
    Node *cur = temp;
    Node *prev = pn;
    while(n > 1)
    {
        for (int i = 1; i <= m-1; i++) //search for one's next to be deleted
        {
            prev = cur;
            cur = cur->next;
        }
        Node *tem = cur;
        prev->next = cur->next;
        cur = cur->next;
        cout << tem->id << " ";
        // Node *tem = cur->next;
        // cur->next = cur->next->next;
        // cur = cur->next;
        delete tem;
        --n;
    }
    return cur;
}

// have changed for homework 2

int main(){
    int m,n;
    cin >> n >> m;
    Node *rt = mkCircle_del(n ,m);
    cout << rt->id;
    
    
}