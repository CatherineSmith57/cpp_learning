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

enum model{one,two};

Node* create_tree(istringstream &in){
    int num;
    if (!(in >> num))
    {
        return nullptr;
    }
    if (num == -1)
    {
        return nullptr;
    }
    Node* node = new Node(num);
    node->lchild = create_tree(in);
    node->rchild = create_tree(in);
    return node;
    
}

string pre_ordered(Node* &root){
    string pre_order = "";
    if (root == nullptr)
    {
        return "#";
    }
    string left = pre_ordered(root->lchild);
    string right = pre_ordered(root->rchild);
    pre_order = to_string(root->data) + " " + left + " " + right; 
    return pre_order;
}

Node* deorder(istringstream &in){
    string num;
    //cout << num << " ";
    if(!(in >> num) || num == "#") // problem is that num is '#'，and in >> num is false
    {
        //cout << num;
        return nullptr;
    }

    Node* node = new Node(stoi(num));
    node->lchild = deorder(in);
    node->rchild = deorder(in);
    return node;
    
}

string middle_ordered(Node* root){
    
    if (root == nullptr)
    {
        return "";
    }
    string left = middle_ordered(root->lchild);
    string right = middle_ordered(root->rchild);
    string middle_or = left + " " + to_string(root->data) + " " + right;
    return middle_or;
}

void print(string order,model select){
    istringstream in(order);
    string token;
    bool f = 1;
    switch (select)
    {
    case one:
        while (in >> token)
        {
            if (f)
            {
                cout << token;
                f = 0;
            }
            else cout << "," << token;
        }
        break;
    case two:
        while (in >> token)
        {
            if (f)
            {
                cout << token;
                f = 0;
            }
            else cout << " " << token;
        }
        break;
    default:
        break;
    }
    cout << endl;
    
}

int main(){
    string order;
    getline(cin,order);
    istringstream in(order);
    Node* root;
    root = create_tree(in);
    string pre_order = pre_ordered(root);   //blank & num & #
    in.clear();
    in.str(pre_order);
    //cout << pre_order << endl;

    root = deorder(in);                     // should i delete?
    string middle_order = middle_ordered(root); //blank & num
    //cout << middle_order << endl;
    print(pre_order,one);
    print(middle_order,two);
}