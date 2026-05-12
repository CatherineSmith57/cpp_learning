#include <iostream>
#include <sstream>
#include <string>
using namespace std;
struct Node
{
    int data;
    Node* lchild;
    Node* rchild;
    Node(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

Node* build_tree(istringstream &in){
    int num;
    if (!(in >> num) || num == -1)
    {
        return nullptr;
    }
    Node* root = new Node(num);
    root->lchild = build_tree(in);
    root->rchild = build_tree(in);
    return root;
}

int cnt_nodes(Node* root){
    if (!root)
    {
        return 0;
    }
    return cnt_nodes(root->lchild) + cnt_nodes(root->rchild) + 1;
}
int main(){
    string tree;
    getline(cin,tree);
    istringstream in(tree);
    Node* root = build_tree(in);
    cout << cnt_nodes(root);
}