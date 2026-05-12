#include <iostream>
#include <string>
#include <sstream>
using namespace std;
struct Node
{
    int data;
    Node* lchild;
    Node* rchild;
    Node(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

Node* build_tree(istringstream& in){
    int num;
    if (!(in >> num) || num == -1)
    {
        return nullptr;
    }
    Node* newn = new Node(num);
    newn->lchild = build_tree(in);
    newn->rchild = build_tree(in);
    return newn;
}

bool is_tree_same(Node* bt1,Node* bt2){
    if (!bt1 && !bt2)
    {
        return 1;
    }
    else if (bt1 && bt2 && bt1->data == bt2->data)
    {
        return is_tree_same(bt1->lchild,bt2->lchild) && is_tree_same(bt1->rchild,bt2->rchild);
    }
    else return 0;
}

int main(){
    string str1,str2;
    getline(cin,str1);
    getline(cin,str2);
    istringstream in1(str1);
    istringstream in2(str2);
    Node* bt1 = build_tree(in1);
    Node* bt2 = build_tree(in2);
    if (is_tree_same(bt1,bt2))
    {
        cout << "YES";
    }
    else cout << "NO";
}
