#include <iostream>
#include <sstream>
#include <string>
using namespace std;
struct Btnode
{
    int data;
    //bool ltag,rtag;
    Btnode *lchild, *rchild;
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* create_bt(istringstream& in){
    
}

int main(){
    int p,q;
    cin >> p >> q;
    cin.ignore();
    string bst;
    getline(cin,bst);
    istringstream strin(bst);
    
    create_bt(strin);
    
}