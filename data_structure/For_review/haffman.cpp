#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Node {
    int weight;
    Node* left;
    Node* right;

    Node(int w) : weight(w), left(nullptr), right(nullptr) {}
};

struct Cmp {
    bool operator()(Node* a, Node* b) {
        return a->weight > b->weight;
    }
};

Node* buildHuffmanTree(priority_queue<Node*, vector<Node*>, Cmp>& pq) {
    if (pq.empty()) {
        return nullptr;
    }

    // TODO:
    // 当优先队列里不止一个结点时，重复执行：
    // 1. 取出权值最小的结点 left
    // 2. 取出权值次小的结点 right
    // 3. 创建新父结点 parent，权值 = left->weight + right->weight
    // 4. parent->left = left, parent->right = right
    // 5. 把 parent 再放回优先队列
    //
    // 最后队列里剩下的唯一结点，就是整棵 Huffman 树的根

    return pq.top();
}

void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->weight << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    cout << root->weight << " ";
    inorder(root->right);
}

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int getWPL(Node* root, int depth) {
    if (root == nullptr) {
        return 0;
    }

    if (root->left == nullptr && root->right == nullptr) {
        return root->weight * depth;
    }

    return getWPL(root->left, depth + 1) + getWPL(root->right, depth + 1);
}

int main() {
    int n;
    cin >> n;

    priority_queue<Node*, vector<Node*>, Cmp> pq;

    for (int i = 0; i < n; i++) {
        int w;
        cin >> w;
        pq.push(new Node(w));
    }

    Node* root = buildHuffmanTree(pq);

    // 演示输出
    preorder(root);
    cout << "\n";
    cout << getWPL(root, 0) << "\n";

    destroyTree(root);
    return 0;
}
