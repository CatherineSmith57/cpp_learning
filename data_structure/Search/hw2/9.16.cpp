//问题： 输入卡你，说n个，还是用getline读一整行才过掉所有数据点
//ac after a hard work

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
    while (getline(cin,data))
    {
        if (data != "")
        {
            break;
        }
        
    }
    
    
    istringstream sin(data);
    int x;
    int i = 0;
    while (sin >> x)
    {
       // cout << x;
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
            i++;
            continue;
        }
        while (cur == nullptr)
        {
            q.pop();
            cur = q.front();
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
        
    }
    return root;
}


int findk(Btnode* root,int k){
    int ans = -1;
    Btnode* cur = root;
    while (cur)
    {
        if (k < cur->data)
        {
            ans = ans == -1 ? cur->data: min(cur->data,ans);
            cur = cur->lchild;
        }
        else{
            cur = cur->rchild;
        }
    }
    return ans;
}
void pre_bt(Btnode* root)
{
    if (!root)
    {
        return;
    }
    cout << root->data << " ";
    pre_bt(root->lchild);
    pre_bt(root->rchild);
}
int main(){
    int n;
    cin >> n;
    Btnode* root = create_bt(n);
    //pre_bt(root);
    int k;
    cin >> k;
    cout << findk(root, k);
    return 0;
}