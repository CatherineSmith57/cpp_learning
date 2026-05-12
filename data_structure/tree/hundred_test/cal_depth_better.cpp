#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node
{
    int data;
    Node* lchild;
    Node* rchild;
    Node():data(-1),lchild(nullptr),rchild(nullptr){}
    Node(int v):data(v),lchild(nullptr),rchild(nullptr){}
};

Node* create_tree(istringstream& in){
    int num;
    if (!(in >> num))
    {
        return nullptr;
    }
    if (num == -1)
    {
        return nullptr;
    }
    Node* new_node = new Node(num);
    new_node->lchild = create_tree(in);
    new_node->rchild = create_tree(in);
    return new_node;
}

int get_depth(Node* root){
    if (root == nullptr)
    {
        return 0;
    }
    int lde = get_depth(root->lchild);
    int rde = get_depth(root->rchild);
    return (lde > rde ? lde : rde) + 1;
}

int main(){
    string order;
    getline(cin,order);
    istringstream in(order);
    Node* root;
    root = create_tree(in);
    int depth = get_depth(root);
    cout << depth;
}