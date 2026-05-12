#include <iostream>
#include <string>
#include <sstream>
#define MAX_SIZE 100
using namespace std;

template<class T>
struct btNode
{
    T data;
    btNode<T>* lchild;
    btNode<T>* rchild;
    btNode<T>():data(T()),lchild(nullptr),rchild(nullptr){}
    btNode<T>(T v):data(v),lchild(nullptr),rchild(nullptr){}
};
template<class T>
struct btree
{
    btNode<T>* root;
    btree<T>():root(nullptr){}
};
// middle order is symmetric

btree<int>* tree = new btree<int>();
int pre_od[MAX_SIZE];
int num;
void mk_bt(int& i,btNode<int>*& curn){
    if (i >= num)
    {
        return ;
    }
    int v = pre_od[i];
    if (!curn && v != -1)
    {
        btNode<int>* nd = new btNode<int>(v);
        curn = nd;
        i++;
        mk_bt(i,curn->lchild);
        i++;
        mk_bt(i,curn->rchild);
    }
    // else if (v !=-1)
    // {
    //     btNode<int>* nd = new btNode<int>(pre_od[i]);
    //     curn->lchild = nd;
    //     i++;
    //     mk_bt(i,curn->lchild);
    //     i++;
    //     mk_bt(i,curn->rchild);
    // }
}
void middle_order(int res[],int &i,btNode<int>* curn ){
    if (i < num)
    {
        if (curn)
        {
            middle_order(res,i,curn->lchild);
            res[i] = curn->data; i++;
            middle_order(res,i,curn->rchild);
        }
        else{
            res[i] = -1;
            i++;
        }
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
    num = i;
    i = 0;
    mk_bt(i,tree->root);
    int midod[MAX_SIZE]; i = 0;
    middle_order(midod,i,tree->root);
    for (int i = 0; i < num/2; i++)
    {
        //cout << midod[i] << " ";
        if (midod[i] != midod[num-i-1])
        {
            cout << "NO" ;
            return 0;
        }
        
    }
    cout << "YES" ;
    return 0;
}