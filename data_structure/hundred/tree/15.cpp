#include <iostream> 
#include <string>
#include <vector>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(){}
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

struct Btree
{
    void insert(int v,Btnode*& root){
        if (!root){
            root = new Btnode(v);
        }
        else{
            if (v > root->data)
            {
                insert(v,root->rchild);
            }
            else insert(v,root->lchild);
        }
    }
    string find_v(int v,Btnode* root){
        if (!root)
        {
            return "YES";
        }
        if (root->data == v)
        {
            /* code */
        }
        
        
    }
};


int main(){
    int n;
    cin >> n;
    Btree bt;
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        string instr;
        cin >> instr;
        if (instr == "INSERT")
        {
            int v;
            cin >> v;
            bt.insert(v,root);
        }
        else if (instr == "FIND")
        {
            bt
        }
        
    }
      
}