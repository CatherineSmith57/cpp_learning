#include <iostream>
// #include <string>
// #include <sstream>
#include <queue>
using namespace std;

struct Btnode{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(char c):data(c),lchild(nullptr),rchild(nullptr){}
};

Btnode* create_bt(){
    int n;
    cin >> n;
    Btnode* node[1001] = {nullptr};
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        char x,l,r;
        cin >> x >> l >> r;

        if (!node[x-'A'])
        {
            Btnode* nn = new Btnode(x);
            node[x-'A'] = nn;
        }
        if (l != '#' && !node[l-'A'])
        {
            Btnode* nn = new Btnode(l);
            node[l-'A'] = nn;   
        }
        if (r != '#' && !node[r-'A'])
        {
            Btnode* nn = new Btnode(r);
            node[r-'A'] = nn;   
        }
        if (l != '#') node[x-'A']->lchild = node[l-'A'];
        else node[x-'A']->lchild = nullptr;

        if (r != '#') node[x-'A']->rchild = node[r-'A'];
        else node[x-'A']->rchild = nullptr;
        if (i == 0)
        {
            root = node[x-'A'];   
        }
    }
    return root;
}
int depth = 1;
queue<Btnode*> q;
void find_minD(char val){
    Btnode *last,*nlast = nullptr;
    if (q.empty())
    {
        return;
    }
    last = q.front();
    while (!q.empty())
    {
        Btnode* root = q.front();
        q.pop();
        if (!root){continue;}
        if (root->data == val)
        {
            return ;
        }
        if (last && last == root)
        {
            
            if (root->lchild)
            {
                q.push(root->lchild);
                nlast = root->lchild;
            }
            if (root->rchild)
            {
                q.push(root->rchild);
                nlast = root->rchild;
            }
            last = nlast;
            depth++;
        }
        else{
            if (root->lchild)
            {
                q.push(root->lchild);
                nlast = root->lchild;
            }
            if (root->rchild)
            {
                q.push(root->rchild);
                nlast = root->rchild;
            }
        }
    }
    
}
int main(){
    Btnode* root = create_bt();
    char val;
    cin >> val;
    q.push(root);
    find_minD(val);
    cout << depth;
}
/*7

A B C

B D E

C # F

D # #

E # #

F G #

G # #

E*/
