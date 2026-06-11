#include <iostream>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int x) : data(x), lchild(nullptr), rchild(nullptr) {}
};

bool is_leaf(Btnode* root)
{
    return !root->lchild && !root->rchild;
}

void insert_bt(Btnode* &root, int x)
{
    if (!root)
    {
        root = new Btnode(x);
        return;
    }

    if (x < root->data)
    {
        insert_bt(root->lchild, x);
    }
    else if (x > root->data)
    {
        insert_bt(root->rchild, x);
    }
}

Btnode* create_bt(int n)
{
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        insert_bt(root, x);
    }
    return root;
}

void pre_bt(Btnode* root)
{
    if (!root)
    {
        return;
    }
    cout << root->data << " ";
    pre_bt(root->lchild);
    pre_bt(root->rchild);
}

Btnode* findlchimax(Btnode* root)
{
    if (!root) return nullptr;
    if (!root->rchild)
    {
        return root;
    }
    return findlchimax(root->rchild);
}

Btnode* findrchimin(Btnode* root)
{
    if (!root) return nullptr;
    if (!root->lchild)
    {
        return root;
    }
    return findrchimin(root->lchild);
}

int remove_max(Btnode* &root)
{
    if (root->rchild)
    {
        return remove_max(root->rchild);
    }

    int value = root->data;
    Btnode* temp = root;
    root = root->lchild;
    delete temp;
    return value;
}

void deletex(Btnode* &root, int x)
{
    if (!root)
    {
        return;
    }
    if (x < root->data)
    {
        deletex(root->lchild,x);
    }
    else if (x > root->data)
    {
        deletex(root->rchild,x);
    }
    else{
        if (is_leaf(root)){
            delete root;
            root = nullptr;
        }
        else{
            if (root->lchild && root->rchild)
            {
                root->data = remove_max(root->lchild);
            }
            else if (root->lchild)
            {
                Btnode* temp = root;
                root = root->lchild;
                delete temp;
            }
            else
            {
                Btnode* temp = root;
                root = root->rchild;
                delete temp;
            }
        }
    }
}

int main()
{
    int n, m;
    cin >> n;
    Btnode* root = create_bt(n);
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int x;
        cin >> x;
        deletex(root,x);
    }
    pre_bt(root);
    return 0;
}
