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

void in_order(Btnode* node,vector<int>& list){
    
    if (!node)
    {
        return;
    }
    
    in_order(node->lchild,list);

    list.push_back(node->data);
    
    in_order(node->rchild,list);
    
}

void find_kmin(int k,vector<int>& list){
    cout << list[k-1];
    
}
int main(){
    int k;
    cin >> k;
    cin.ignore();
    Btnode* root = build_bt();
    vector<int> list;
    in_order(root,list);
    find_kmin(k,list);
    //cout << find_min(root) <<" " << find_max(root);
}