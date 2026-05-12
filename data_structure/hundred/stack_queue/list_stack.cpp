#include <iostream>
#include <string>
using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node(int v):data(v),prev(nullptr){}
};

struct list_stack
{
    Node* topptr;
    list_stack():topptr(nullptr){}
    void push(int v){
        Node* nn = new Node(v);
        if (!topptr)
        {
            topptr = nn;

        }
        else{
            nn->prev = topptr;
            topptr = nn;
        }
    }
    void pop(){
        Node* t = topptr;
        topptr = topptr->prev;
        delete t;

    }
    bool is_empty(){return topptr == nullptr;}
    int top(){return topptr->data;}
};
int main(){
    int m;
    cin >> m;
    list_stack* ls = new list_stack();
    for (int  i = 0; i < m; i++)
    {
        string instru;
        cin >> instru;
        if (instru == "PUSH")
        {
            int num;
            cin >> num;
            ls->push(num);
        }
        else  if (instru == "POP")
        {
            if (ls->is_empty())
            {
                cout << "EMPTY" << endl;
            }
            else 
                cout << ls->top() << endl;
            ls->pop();
        }
        else if (instru == "TOP")
        {
            if (ls->is_empty())
            {
                cout << "EMPTY" << endl;
            }
            else 
                cout << ls->top() << endl;
        }
        else if (instru == "IS_EMPTY")
        {
            if (ls->is_empty())
            {
                cout << "YES" << endl;
                
            }
            else cout << "NO" << endl;
        }
        
    }
    

}