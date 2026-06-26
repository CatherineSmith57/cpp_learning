// max in min
#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cstring>
#include <cctype>
using namespace std;

struct Btnode
{
    int data;
    Btnode *lchild;
    Btnode *rchild;
    Btnode (int d):data(d),lchild(nullptr),rchild(nullptr){}
};
Btnode* nodes[999999] = {nullptr};

Btnode* build_bt(){
    int n;
    cin >> n;

    memset(nodes,0,sizeof(nodes));
    Btnode* root = nullptr;

    for (int i = 0; i < n; i++)
    {
        string dad,lc,rc;
        int ro = 0,l = 0,r = 0;
        cin >> dad >> lc >> rc;
        if (dad != "#")
            ro = stoi(dad);
        if (lc != "#")
            l = stoi(lc);
        if (rc != "#")
            r = stoi(rc);

        if (!nodes[ro])
        {
            nodes[ro] = new Btnode(ro);
        }
        if (lc != "#" && !nodes[l])
        {
            nodes[l] = new Btnode(l);
        }
        if (rc != "#" && !nodes[r])
        {
            nodes[r] = new Btnode(r);
        }
        nodes[ro]->lchild =( lc == "#" )? nullptr : nodes[l];
        nodes[ro]->rchild =( rc == "#" )? nullptr : nodes[r];
        if (i == 0)
        {
            root = nodes[ro];
        }
        
    }
    return  root;
}

bool is_leaf(Btnode* root){
    return !root->lchild && !root->rchild;
}

int max_in_min(Btnode* root){
    static stack<int> all_Res;
    static stack<int> min_flow;
    if (!root)
    {
        return 0;
    }
    if(min_flow.empty()) min_flow.push(root->data);
    int cur_top = min_flow.top();
    if (root->data < cur_top)
    {
        min_flow.push(root->data);
        cur_top = root->data;
    }
    
    if (is_leaf(root))
    {
        
        if (all_Res.empty() || cur_top > all_Res.top())
        {
            all_Res.push(cur_top);
        }
    }
    max_in_min(root->lchild);
    max_in_min(root->rchild);
    if (root->data == cur_top)
    {
        min_flow.pop();
    }
    return all_Res.empty() ? 0 : all_Res.top();
}

void get_path(Btnode* root,int res){
    static vector<int> path;
    static bool found_leaf = 0; 
    static bool to_leaf = 0;
    if (!root)
    {
        return;
    }
    path.push_back(root->data);
    if (root->data == res)
    {
        to_leaf = 1;
        path.push_back(res);
    }
    if (to_leaf)
    {
        get_path(root->lchild,res);
        if (found_leaf)
        {
            return;
        }
        else get_path(root->rchild,res);
    }
    if (is_leaf(root))
    {
        for (int i : path)
        {
            cout << i << " ";
        }
        
    }
    
    path.pop_back();
}

int main(){
    Btnode* root = build_bt();
    int res = max_in_min(root);
    cout << res << endl;
    get_path(root,res);
    return 0;
}

/*
// max in min
#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

struct Btnode
{
    int data;
    Btnode *lchild;
    Btnode *rchild;
    Btnode (int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* build_bt(){
    int n;
    cin >> n;
    Btnode* nodes[999999] = {nullptr};
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        string dad,lc,rc;
        int ro = 0,l = 0,r = 0;
        cin >> dad >> lc >> rc;
        if (dad != "#")
            ro = stoi(dad);
        if (lc != "#")
            l = stoi(lc);
        if (rc != "#")
            r = stoi(rc);

        if (!nodes[ro])
        {
            nodes[ro] = new Btnode(ro);
        }
        if (lc != "#" && !nodes[l])
        {
            nodes[l] = new Btnode(l);
        }
        if (rc != "#" && !nodes[r])
        {
            nodes[r] = new Btnode(r);
        }
        nodes[ro]->lchild =( lc == "#" )? nullptr : nodes[l];
        nodes[ro]->rchild =( rc == "#" )? nullptr : nodes[r];
        if (i == 0)
        {
            root = nodes[ro];
        }
        
    }
    return  root;
}

bool is_leaf(Btnode* root){
    return !root->lchild && !root->rchild;
}

int max_in_min(Btnode* root){
    static stack<int> all_Res;
    static stack<int> min_flow;
    if (!root)
    {
        return 0;
    }
    if(min_flow.empty()) min_flow.push(root->data);
    int this_res = min_flow.top();
    if (root->data < this_res)
    {
        min_flow.push(root->data);
        this_res = root->data;
    }
    
    if (is_leaf(root))
    {
        
        if (all_Res.empty() || this_res > all_Res.top())
        {
            all_Res.push(this_res);
        }
    }
    max_in_min(root->lchild);
    max_in_min(root->rchild);
    if (root->data == min_flow.top())
    {
        min_flow.pop();
    }
    return all_Res.empty() ? 0 : all_Res.top();
}

int main(){
    Btnode* root = build_bt();
    int res = max_in_min(root);
    cout << res;
}

*/
