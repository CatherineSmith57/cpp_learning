/*分别是中序、后序和层序遍历序列*/
#include <iostream>
#include <string>
#include <sstream>
#include <queue>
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

string m_order(Node* root){
    if (!root)
    {
        return "";
    }
    string left = m_order(root->lchild);
    string roo = to_string(root->data);
    string right = m_order(root->rchild);
    return left + " " + roo + " " + right; 
}

string post_order(Node* root){
    if (!root)
    {
        return "";
    }
    string left = post_order(root->lchild);
    string right = post_order(root->rchild);
    string roo = to_string(root->data);
    return left + " " + right + " " + roo;
}
Node *last,*nlast;
queue<Node*> q;
string level_order(queue<Node*> &q){
    string res = "";
    if (q.empty()) return "";
    Node* root = q.front();
    if (!root)
    {
        q.pop();

        return " " + level_order(q);
    }
    else if (root == last)
    {
        q.push(root->lchild);
        q.push(root->rchild);
        if (root->lchild) nlast = root->lchild;
        if (root->rchild) nlast = root->rchild;
        last = nlast;
        q.pop();
        res = to_string(root->data) + " " + level_order(q);
        return res;
    }
    else{
        q.push(root->lchild);
        q.push(root->rchild);
        if (root->lchild) nlast = root->lchild;
        if (root->rchild) nlast = root->rchild;
        q.pop();
        res = to_string(root->data) + " " + level_order(q);
        return res;
    }
}

void print(istringstream &in){
    int num;
    bool f = 1;
    while (in >> num)
    {
        if (f)
        {
            cout << num;
            f = 0;
        }
        else cout << " " << num ;
    }
    cout << endl;
}

int main(){
    string tree;
    getline(cin,tree);
    istringstream in(tree);
    Node* root = build_tree(in);
    string middle = m_order(root);
    string post = post_order(root);
    last = root;
    nlast = nullptr;
    q.push(root);
    string level = level_order(q);
    in.clear(); in.str(middle); print(in);
    in.clear(); in.str(post); print(in);
    in.clear(); in.str(level); print(in);
}