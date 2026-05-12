#include <iostream>
#include <string>
#include <sstream>
#include <queue>
using namespace std;

struct btNode
{
    int data;
    btNode* lchild;
    btNode* rchild;
    btNode():data(-1),lchild(nullptr),rchild(nullptr){}
    btNode(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

struct btree
{
    btNode* root;
    int depth;
    btNode* last;
    btNode* nlast;
    btree():depth(0), root(nullptr),last(root),nlast(nullptr) {}
    void find_depth(queue<btNode*> &q);
};

void btree::find_depth(queue<btNode*> &q){
    if (q.empty()) return;
    btNode* node = q.front();
    if (node == nullptr)
    {
        if (!q.empty())
        {
            q.pop();
        }
        find_depth(q);
    }
    else if (node != nullptr && last == node)
    {
        //cout << node->data <<endl;
        q.push(last->lchild);
        q.push(last->rchild);
        if (last->lchild)
        {
            nlast = last->lchild;
        }
        if (last->rchild)
        {
            nlast = last->rchild;
        }
        last = nlast;
        q.pop();
        depth++;
        if (last == nullptr)
        {
            return ;
        }
        find_depth(q);
    }
    else{
        //cout << node->data <<endl;
        q.push(node->lchild);
        q.push(node->rchild);
        q.pop();
        if (node->lchild)
        {
            nlast = node->lchild;
        }
        if (node->rchild)
        {
            nlast = node->rchild;
        }
        find_depth(q);
    }

}
btNode* create_child(queue<int> &ptree){
    if (ptree.empty())
    {
        return nullptr;
    }
    else if (ptree.front() == -1)
    {
        ptree.pop();
        return nullptr;
    }
    
    btNode* roon = new btNode(ptree.front());
    ptree.pop();
 
    roon->lchild = create_child(ptree);
    roon->rchild = create_child(ptree);
    return roon;
}


btree* create(queue<int> &ptree){
    btree* new_bt = new btree();      // stack value
    if (ptree.empty() || ptree.front() == -1)
    {
        return nullptr;
    }
    new_bt->root = new btNode(ptree.front());
    ptree.pop();
    new_bt->root->lchild = create_child(ptree);
    new_bt->root->rchild = create_child(ptree);
    return new_bt;
}

int main(){
    string pre_tree;
    getline(cin,pre_tree);
    istringstream strin(pre_tree);
    // input
    queue<int> ptree;           // pre tree
    btree* bt = new btree();
    int num;
    while (strin >> num)
    {
        ptree.push(num);
    }
    bt = create(ptree);
    queue<btNode*> q;           // done
    q.push(bt->root);
    bt->last = bt->root;
    bt->find_depth(q);
    cout << bt->depth;
}