#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int getHeight(Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return root->height;
}

int getBalance(Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return getHeight(root->left) - getHeight(root->right);
}

void updateHeight(Node* root) {
    if (root == nullptr) {
        return;
    }

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    root->height = max(leftHeight, rightHeight) + 1;
}

Node* rotateRight(Node* y) {
    // TODO:
    // 1. 找到新的根 x = y->left
    // 2. 暂存 x 的右子树 T2
    // 3. 让 x->right = y
    // 4. 让 y->left = T2
    // 5. 先更新 y 的高度，再更新 x 的高度
    // 6. 返回新的根 x

    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    // TODO:
    // 1. 找到新的根 y = x->right
    // 2. 暂存 y 的左子树 T2
    // 3. 让 y->left = x
    // 4. 让 x->right = T2
    // 5. 先更新 x 的高度，再更新 y 的高度
    // 6. 返回新的根 y

    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* rebalance(Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    updateHeight(root);
    int balance = getBalance(root);

    // TODO:
    // 按 4 种失衡情况调整
    //
    // 1. LL:
    //    balance > 1 且 root->left 的平衡因子 >= 0
    //    直接右旋
    //
    
    if (balance > 1 && getBalance(root->left) >= 0)
    {
        rotateRight(root);
    }
    

    // 2. LR:
    //    balance > 1 且 root->left 的平衡因子 < 0
    //    先对左孩子左旋，再对 root 右旋
    //

    else if (balance > 1 && getBalance(root->left) < 0)
    {
        rotateLeft(root->left);
        rotateRight(root);
    }

    // 3. RR:
    //    balance < -1 且 root->right 的平衡因子 <= 0
    //    直接左旋
    //
    else if (balance < -1 && getBalance(root->left) <= 0)
    {
        rotateLeft(root);
    }
    
    // 4. RL:
    //    balance < -1 且 root->right 的平衡因子 > 0
    //    先对右孩子右旋，再对 root 左旋
    else 
    {
        rotateRight(root->right);
        rotateLeft(root);
    }
    return root;
}

Node* insert(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        return root;
    }

    return rebalance(root);
}

Node* findMin(Node* root) {
    Node* cur = root;
    while (cur != nullptr && cur->left != nullptr) {
        cur = cur->left;
    }
    return cur;
}

Node* removeNode(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;
    }

    if (key < root->key) {
        root->left = removeNode(root->left, key);
    } else if (key > root->key) {
        root->right = removeNode(root->right, key);
    } else {
        // TODO:
        // 删除时分 3 种情况
        //
        // 1. 没有左孩子
        //    保存 root->right
        //    delete root
        //    返回右孩子
        //
        
        // 2. 没有右孩子
        //    保存 root->left
        //    delete root
        //    返回左孩子
        //
        // 3. 左右孩子都在
        //    找右子树最小结点 successor
        //    用 successor->key 覆盖 root->key
        //    再去右子树删除 successor
    }

    if (root == nullptr) {
        return nullptr;
    }

    return rebalance(root);
}

Node* buildTreeByInsert(int n) {
    Node* root = nullptr;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        root = insert(root, x);
    }
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    cout << root->key << " ";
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

int main() {
    int n;
    cin >> n;

    Node* root = buildTreeByInsert(n);

    // 下面是演示输出
    inorder(root);
    cout << "\n";

    destroyTree(root);
    return 0;
}
