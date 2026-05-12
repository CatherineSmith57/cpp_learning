#include <iostream>
#include <sstream>
#include <string>
#define MAXSIZE 100
using namespace std;

template<class T>
struct btNode
{
    T data;
    btNode<T>* lchild;
    btNode<T>* rchild;
    btNode<T>():data(T()), lchild(nullptr), rchild(nullptr){}
    btNode<T>(T v):data(v),lchild(nullptr),rchild(nullptr){}
};
template<class T>
struct btree
{
    btNode<T>* root;
    btree<T> ():root(nullptr){}
};

btree<int>* tree = new btree<int>();
int pre_od[MAXSIZE];
int real_num;

void creat_tree(int &i,btNode<int>* &curn){
    if (i >= real_num)
    {
        return;
    }
    int v = pre_od[i];
    if (v != -1)
    {
        btNode<int>* nn =new btNode<int>(v);
        curn = nn; i++;
        creat_tree(i,curn->lchild);
        creat_tree(i,curn->rchild);
    }
    else{
        i++;
        return;
    } 
}

void flip(btNode<int>* &curn){        //pre order
    if (curn)
    {
        flip(curn->lchild);
        flip(curn->rchild);
        btNode<int>* t = curn->lchild;
        curn->lchild = curn->rchild;
        curn->rchild = t;
    }
}

void display(btNode<int>* &curn){

    if (curn)
    {
        cout << curn->data << " ";
        display(curn->lchild);
        display(curn->rchild);
    }
}

int main(){
    string lin;
    getline(cin,lin);
    istringstream strin(lin);
    int x,i = 0;
    while (strin >> x)
    {
        pre_od[i] = x;
        i++;
    }
    real_num = i;
    i = 0;
    creat_tree(i,tree->root);
    flip(tree->root);
    display(tree->root);
}