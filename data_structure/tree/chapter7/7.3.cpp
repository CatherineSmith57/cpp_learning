#include <iostream>
#include <string>
#include <sstream>
using namespace std;
struct Btnode
{
    char data;
    Btnode* lchild;
    Btnode* rchild;
    Btnode():data(char()),lchild(nullptr),rchild(nullptr){}
    Btnode(char c):data(c),lchild(nullptr),rchild(nullptr){}
};

char res[900];
int index = 0;
void find_leaves(Btnode* root){
    if (!root) return;
    
    if (!root->lchild && !root->rchild)
    {
        res[index++] = root->data;
    }
    if (root->lchild)
        find_leaves(root->lchild);
    if (root->rchild)
        find_leaves(root->rchild);
}
bool is_letter(char c){
    return c >= 'A' && c <= 'Z';
}


Btnode* build_bt_from_brackets(string raw){
    Btnode* st[900];
    int len = raw.length();
    int top = -1;
    Btnode* root;
    Btnode* p;
    int tag = 0;      //1 left  2 right
    for (int i = 0; i < len; i++)
    {
        char c = raw[i];
        if (is_letter(c))
        {
            Btnode* nn = new Btnode(c);
            p = nn;
            if (tag == 1)
            {
                st[top]->lchild = nn;
            }
            else if (tag == 2)
            {
                st[top]->rchild = nn;
            }
            else root = nn;
        }
        else if (c == '(')
        {
            tag = 1;
            st[++top] = p; // 入栈意味着有孩子
        }
        else if (c == ')')
        {
            top--;
        }
        else if (c == ',')
        {
            tag = 2;
        }
        
        
    }
    return root;
}

int main(){
    string str;
    getline(cin,str);
    //str = pre_bt(str);
    //istringstream in(str);
    Btnode* root = build_bt_from_brackets(str);
    find_leaves(root);
    for (int j = index-1;j >= 0;j--)
    {
        cout << res[j] << " ";
    }

}