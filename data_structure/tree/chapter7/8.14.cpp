//build haffman tree


#include <iostream>
#include <string>
#include <queue>
using namespace std;


struct BTNode {
    char ch;       // 编码的字符或者为空
    int data;      // 权值
    BTNode* lchild;
    BTNode* rchild;
    BTNode(char c, int d) : ch(c), data(d), lchild(nullptr), rchild(nullptr) {}
};

struct btData {
    char c;
    int w;
} arr[21];



int n;
string nodes[256];
BTNode* build_bt(){
    
}

bool is_c(char c){
    return c >= 'A' && c <= 'z';
}

void hfmc(BTNode* root,string code){
    if (!root)
    {
        return ;
    }
    if (is_c(root->ch))
    {
        nodes[root->ch] = code;
        return ;
    }
    else{
        hfmc(root->lchild,code + "0");
        hfmc(root->rchild,code + "1");
    }
    
}
void haffman_code(BTNode* root){
    hfmc(root->lchild,"0");
    hfmc(root->rchild,"1");

}
void print(){
    for (int i = 0; i < n; i++)
    {
        cout << nodes[arr[i].c] << " ";
    }
}
int main(){
    BTNode* root = build_bt();
    haffman_code(root);
    print();
}