#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

struct Node
{
    int val;
    Node* next;
    Node* prev;
};

struct Stack
{
    int cap;
    Node* top;
    void pop();
    void push(int);
    void ini();
    int size();
};

void Stack::pop(){    
    Node* t = top;
    top = top->prev;
    delete t;
    cap--;
}

void Stack::push(int nv){
    Node* new_node = new Node;
    new_node->val = nv;
    new_node->next = nullptr;
    new_node->prev = top;
    top = new_node;
    cap++;
}

void Stack::ini(){
    top = nullptr;
    cap = 0;
}

int Stack::size(){

    return cap;
}

int main(){
    Stack* s = new Stack;
    int n,T,k = 0;
    string instru;
    //char rt[99999];
    vector<char> box;
    s->ini();
    cin >> T;
    for (int i = 0; i < T; i++)
    {
        cin >> n;
        for (int j = 0; j < n; j++)
        {
            cin >> instru;
            if (instru == "push")
            {
                int e;
                cin >> e;
                s->push(e);
            }
            else if (instru == "pop")
            {
                if (s->top)                
                    s->pop();
                else {
                    //rt[k] = 'E'; //cout << "Empty" << endl;
                    box.push_back('E');
                    ++k;
                }
            }
            else if (instru == "query")
            {
                if (s->top)                
                    //rt[k] = s->top->val + '0'; //cout << s->top->val << endl;
                    box.push_back(s->top->val+'0');
                else box.push_back('A'); // rt[k] = 'A'; //cout << "Anguei!" << endl;
                ++k;
            }
            else {
                //rt[k] =  s->cap + '0';
                box.push_back(s->size());  //s->size();
                ++k;
            }
        }
        
    }
    for (int i = 0; i < k; i++)
    {
        switch (box[i])
        {
        case 'E':
            cout << "Empty" << endl;
            break;
        case 'A':
            cout << "Anguei!" << endl;
            break;
        default:
            cout << box[i] << endl;
            break;
        }
        //cout << box[i] << endl;
        
        
    }
    
    delete s;
}