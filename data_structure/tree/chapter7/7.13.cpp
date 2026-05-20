#include <iostream>
#include <string>
#include <sstream> 
#include <queue>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    int absolute;
    Btnode(int v):data(v),lchild(nullptr),rchild(nullptr),absolute(0){}
};



Btnode* create_bt(istringstream& in){
    int x;
    if (!(in >> x) || x == -1)
    {
        return nullptr;
    }
    Btnode* root = new Btnode(x);
    root->lchild = create_bt(in);
    root->rchild = create_bt(in);
    return root;
}

int max_width(Btnode* root){
    if (!root)
    {
        return 0;
    }
    queue<Btnode*> q;
    int maxw = 0;
    int curw = 0;
    Btnode *last = root,*nlast = nullptr;
    q.push(root);
    while (!q.empty())
    {
        root = q.front();
        q.pop();
        if (root)
        {
            curw++;
        }
        if (last && last == root)
        {
            if (curw > maxw)
            {
                maxw = curw;
            }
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
            curw = 0;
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
    return maxw;   
}

int main(){
    string data;
    getline(cin,data);
    istringstream in(data);
    Btnode* root = create_bt(in);
    int res = max_width(root);
    cout << res;
    return 0;
}

