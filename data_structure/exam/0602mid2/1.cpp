#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

struct Btnode
{
    char data;
    Btnode *lchild;
    Btnode *rchild;
    Btnode (char d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_bt(){
    string in;
    getline(cin,in);
    stack<Btnode*> dads;
    stack<Btnode*> nodes;
    int len = in.length();
    int i = 0;
    Btnode* root = nullptr;
    //A(B(D(,G)),C(E,F))
    bool tagl = 0,tagr = 0;
    while (i < len)
    {
        char c = in[i];
        if (isalpha(c))
        {
            Btnode* nn = new Btnode(c);
            nodes.push(nn);
            i++;
            if (tagl)
            {
                dads.top()->lchild = nn;
                tagl = 0;
            }
            if (tagr)
            {
                dads.top()->rchild = nn;
                tagr = 0;
            }
            
        }
        else if (c == '(')
        {
            dads.push(nodes.top());
            tagl = 1;
            i++;
        }
        else if (c == ',')
        {
            tagl = 0;
            tagr = 1;
            i++;
        }
        else if(c == ')'){
            tagr = 0;
            dads.pop();
            i++;
        }
        if (nodes.size() == 1)
        {
            root = nodes.top();
        }
        
    }
    return root;   
}

void print_post_every(Btnode* root){
    if (!root)
    {
        return ;
    }
    print_post_every(root->lchild);
    print_post_every(root->rchild);
    cout << root->data;
}

int main(){
    Btnode* root = build_bt();
    print_post_every(root);
    return 0;
}