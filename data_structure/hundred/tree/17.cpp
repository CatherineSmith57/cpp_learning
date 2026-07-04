/*17. 判断是否为BST
判断是否为BST
一、问题描述
给定一棵二叉树，判断它是否是二叉搜索树（BST）。

BST的定义：

节点的左子树只包含小于当前节点的数

节点的右子树只包含大于当前节点的数

所有左子树和右子树自身必须也是BST

不存在相等的节点值

二、输入形式
一行若干个整数，表示二叉树的先序遍历序列，空节点用-1表示。

三、输出形式
输出"YES"表示是BST，输出"NO"表示不是BST。

四、样例输入

5 3 2 -1 -1 4 -1 -1 7 6 -1 -1 8 -1 -1
五、样例输出

YES
六、样例说明

    5
   / \
  3   7
 / \ / \
2  4 6  8
满足BST性质。

七、评分标准
共8个测试用例。

八、类库使用要求
必须手动实现二叉树结构。*/

#include <iostream> 
#include <string>
#include <vector>
#include <sstream>
using namespace std;

struct Btnode
{
    int data;
    Btnode* lchild; // prev
    Btnode* rchild; //next
    Btnode(){}
    Btnode(int d):data(d),lchild(nullptr),rchild(nullptr){}
};

Btnode* create_node(istringstream& in){
    int x;
    if (!(in >> x) || x == -1)
    {
        return nullptr;
    }
    Btnode* node = new Btnode(x);
    node->lchild = create_node(in);
    node->rchild = create_node(in);
    return node;
}

Btnode* build_bt(){
    string strin;
    getline(cin,strin);
    istringstream sin(strin);
    Btnode* root = create_node(sin);
    return root;
}

int find_min(Btnode* node){
    if (!node)
    {
        return -1;
    }
    if (node->lchild)
    {
        return find_min(node->lchild);
    }
   // cout << " $$" << node->data << endl;
    return node->data;
}

int find_max(Btnode* node){
    if (!node)
    {
        return -1;
    }
    if (node->rchild)
    {
        return find_max(node->rchild);
    }
   // cout << " $$"  << node->data << endl;
    return node->data;
}

void in_order(Btnode* node,vector<int>& list){
    
    if (!node)
    {
        return;
    }
    
    in_order(node->lchild,list);

    list.push_back(node->data);
    
    in_order(node->rchild,list);
    
}

bool is_bst(vector<int> &list){
    int len = list.size();
    for (int i = 0; i < len-1; i++)
    {
        if (list[i] >= list[i+1])
        {
            return 0;
        }
        
    }
    return 1;
}
int main(){
    // int k;
    // cin >> k;
    // cin.ignore();
    Btnode* root = build_bt();
    vector<int> list;
    in_order(root,list);
    if (is_bst(list))
    {
        cout << "YES";
    }
    else cout << "NO";
    
    //find_kmin(k,list);
    //cout << find_min(root) <<" " << find_max(root);
}