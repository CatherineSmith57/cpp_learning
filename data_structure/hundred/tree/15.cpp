#include <iostream> 
#include <string>
#include <vector>
#include <sstream>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild; // prev
    Btnode* rchild; //next
    Btnode(){}
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* create_node(istringstream& in){
    int x;
    if (!(in >> x) || x == -1)
    {
        return nullptr;
    }
    Btnode* node = new Btnode(x);
    node->lchild = create_node(in);
    node->rchild = create_node(in);
    return node;
}

Btnode* build_bt(){
    string strin;
    getline(cin,strin);
    istringstream sin(strin);
    Btnode* root = create_node(sin);
    return root;
}
int minv,int maxv;
bool is_vertex(Btnode* node){
    return node->data == minv || node->data == maxv;
}

void in_order(Btnode*& node,Btnode*& dad){      //?
    if (!node)
    {
        return;
    }
    Btnode* lchild = node->lchild;
    Btnode* rchild = node->rchild;
    in_order(lchild,node);

    if (is_vertex(node))
    {
        if (node->data == minv)
        {
            node->rchild = dad;
            return;
        }
        else{
            node->lchild = dad;
        }
    }
    
    in_order(rchild,node);
}

int find_min(Btnode* node){
    if (!node)
    {
        return -1;
    }
    if (node->lchild)
    {
        return find_min(node->lchild);
    }
   // cout << " $$" << node->data << endl;
    return node->data;
}

int find_max(Btnode* node){
    if (!node)
    {
        return -1;
    }
    if (node->rchild)
    {
        return find_max(node->rchild);
    }
   // cout << " $$"  << node->data << endl;
    return node->data;
}

int main(){
    Btnode* root = build_bt();
    minv = find_min(root);
    maxv = find_max(root);
    cout << minv <<" " << maxv;
}