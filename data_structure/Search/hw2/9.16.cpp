#include <iostream>
#include <queue>
#include <stack>
#include <sstream>
#include <string>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int x) : data(x), lchild(nullptr), rchild(nullptr) {}
};


Btnode* create_bt(int n)
{
    Btnode* root = nullptr;
    int cnt = 0;
    queue<Btnode*> q;
    string data;
    cin.ignore();
    getline(cin,data);
    istringstream sin(data);
    int x;
    int i = 0;
    while (sin >> x)
    {
        Btnode* new_node ;
        if (x == -1)
        {
            new_node = nullptr;
        }
        else new_node = new Btnode(x);
        q.push(new_node);
        Btnode* cur = q.front();
        if (i == 0)
        {
            root = new_node;
            continue;
        }
        if (cur){
            switch (cnt)
            {
            case 0:
                cur->lchild = new_node;
                cnt++;
                break;
            case 1:
                cur->rchild = new_node;
                cnt = 0;
                q.pop();
                break;
            default:
                break;
            }
        }
        i++;
    }
    return root;
}


int findk(Btnode* root,int k){
    static stack<int> all_Res;
    if (!root)
    {
        return -1;
    }
    if (root->data > k)
    {
        if (all_Res.empty() || root->data < all_Res.top())
        {
            all_Res.push(root->data);
        }
        
    }
    findk(root->lchild,k);
    findk(root->rchild,k);
    return all_Res.empty()? -1 : all_Res.top();
}

int main(){
    int n;
    cin >> n;
    Btnode* root = create_bt(n);
    int k;
    cin >> k;
    cout << findk(root, k);
    return 0;
}