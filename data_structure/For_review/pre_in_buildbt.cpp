#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;

    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

vector<int> preorder;
vector<int> inorder;

Node* buildTree(int preL, int preR, int inL, int inR) {
    if (preL > preR || inL > inR) {
        return nullptr;
    }

    // 前序区间第一个元素一定是当前子树的根
    int rootValue = preorder[preL];
    Node* root = new Node(rootValue);

    // 在中序区间里找到根的位置
    int k = inL;
    while (k <= inR && inorder[k] != rootValue) {
        k++;
    }

    int leftSize = k - inL;

    // 左子树：
    // preorder: preL + 1 ~ preL + leftSize
    // inorder : inL ~ k - 1
    root->left = buildTree(preL + 1, preL + leftSize, inL, k - 1);

    // 右子树：
    // preorder: preL + leftSize + 1 ~ preR
    // inorder : k + 1 ~ inR
    root->right = buildTree(preL + leftSize + 1, preR, k + 1, inR);

    return root;
}

void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->val << " ";
}

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    int n;
    cin >> n;

    preorder.resize(n);
    inorder.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> preorder[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> inorder[i];
    }

    Node* root = buildTree(0, n - 1, 0, n - 1);

    // 用后序遍历检查建树结果
    postorder(root);
    cout << "\n";

    destroyTree(root);
    return 0;
}
