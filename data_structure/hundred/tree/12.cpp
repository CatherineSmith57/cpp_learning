#include <iostream> 
#include <string>
#include <vector>
using namespace std;

vector<int> pr,in,po;
struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_bt(int lp,int rp,int li,int ri)
{
    if (lp > rp || li > ri)
    {
        return nullptr;
    }
    int root = pr[lp];
    Btnode* node = new Btnode(root);
    int k;
    for (int i = li; i <= ri; i++)
    {
        if (in[i] == root)
        {
            k = i;
        }
        
    }
    int leftsize = k - li;  // (ri - li + 1) - (ri - k) - 1;
    /*3 9 20 15 7
      9 3 15 20 7*/
    node->lchild = build_bt(lp+1,lp + leftsize, li , k - 1);  
    node->rchild = build_bt(lp + leftsize + 1,rp, k+1,ri);
    return node;
    
}

void posttree(Btnode* root){
    if (!root)
    {
        return;
    }
    
    posttree(root->lchild);
    posttree(root->rchild);
    cout << root->data << " ";
}
int main(){
    int n;
    cin >> n;
    pr.resize(n);
    in.reserve(n);
    for (int i = 0; i < n; i++)
    {
        cin >> pr[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> in[i];
    }
    Btnode* root = build_bt(0,n-1,0,n-1);
    posttree(root);
}