#include <cctype>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <vector>
using namespace std;

struct ExprNode {
    char data;
    ExprNode* left;
    ExprNode* right;
    int value;
};

static int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

static bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

static ExprNode* createNode(char data) {
    ExprNode* node = new ExprNode();
    node->data = data;
    node->left = nullptr;
    node->right = nullptr;
    node->value = 0;
    return node;
}

static string infixToPostfix(const string& infix) {
    stack<char> ops;
    string postfix;
    postfix.reserve(infix.size());

    for (char rawCh : infix) {
        unsigned char uch = static_cast<unsigned char>(rawCh);
        if (isspace(uch)) {
            continue;
        }

        if (isdigit(uch) || isalpha(uch)) {
            postfix.push_back(rawCh);
        } else if (rawCh == '(') {
            ops.push(rawCh);
        } else if (rawCh == ')') {
            while (!ops.empty() && ops.top() != '(') {
                postfix.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty() && ops.top() == '(') {
                ops.pop();
            }
        } else if (isOperator(rawCh)) {
            while (!ops.empty() && ops.top() != '(' && precedence(ops.top()) >= precedence(rawCh)) {
                postfix.push_back(ops.top());
                ops.pop();
            }
            ops.push(rawCh);
        }
    }

    while (!ops.empty()) {
        postfix.push_back(ops.top());
        ops.pop();
    }

    return postfix;
}

static ExprNode* buildExprTree(const string& postfix) {
    stack<ExprNode*> st;
    for (char rawCh : postfix) {
        unsigned char uch = static_cast<unsigned char>(rawCh);
        if (isdigit(uch) || isalpha(uch)) {
            st.push(createNode(rawCh));
        } else if (isOperator(rawCh)) {
            ExprNode* right = st.top();
            st.pop();
            ExprNode* left = st.top();
            st.pop();
            ExprNode* opNode = createNode(rawCh);
            opNode->left = left;
            opNode->right = right;
            st.push(opNode);
        }
    }
    return st.empty() ? nullptr : st.top();
}

static int evaluateExprTree(ExprNode* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) {
        unsigned char uch = static_cast<unsigned char>(root->data);
        if (isdigit(uch)) {
            return root->data - '0';
        }
        return static_cast<int>(uch);
    }

    int leftVal = evaluateExprTree(root->left);
    int rightVal = evaluateExprTree(root->right);

    switch (root->data) {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case '/': return (rightVal == 0) ? 0 : (leftVal / rightVal);
        default: return 0;
    }
}

static int levelOrderCollectNodes(ExprNode* root, vector<ExprNode*>& nodes, string& seq) {
    nodes.clear();
    seq.clear();
    if (root == nullptr) return 0;

    queue<ExprNode*> q;
    q.push(root);
    while (!q.empty()) {
        ExprNode* node = q.front();
        q.pop();
        nodes.push_back(node);
        seq.push_back(node->data);
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }

    return static_cast<int>(nodes.size());
}

bool is_opran(ExprNode* node) {
    return node->left == nullptr && node->right == nullptr;
}

static int evaluateByReverseLevelOrder(vector<ExprNode*>& levelNodes) {
    for (int i = static_cast<int>(levelNodes.size()) - 1; i >= 0; i--) {
        ExprNode* node = levelNodes[i];
        if (is_opran(node)) {
            unsigned char uch = static_cast<unsigned char>(node->data);
            if (isdigit(uch)) {
                node->value = node->data - '0';
            } else {
                node->value = static_cast<int>(uch);
            }
            continue;
        }

        int leftVal = node->left ? node->left->value : 0;
        int rightVal = node->right ? node->right->value : 0;
        switch (node->data) {
            case '+': node->value = leftVal + rightVal; break;
            case '-': node->value = leftVal - rightVal; break;
            case '*': node->value = leftVal * rightVal; break;
            case '/': node->value = (rightVal == 0) ? 0 : (leftVal / rightVal); break;
            default: node->value = 0; break;
        }
    }

    return levelNodes.empty() ? 0 : levelNodes[0]->value;
}

static void freeTree(ExprNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    string infix;
    getline(cin, infix);

    string postfix = infixToPostfix(infix);
    ExprNode* root = buildExprTree(postfix);

    int result1 = evaluateExprTree(root);
    cout << result1 << "\n";

    vector<ExprNode*> levelNodes;
    string levelSeq;
    levelOrderCollectNodes(root, levelNodes, levelSeq);

    for (int i = static_cast<int>(levelSeq.size()) - 1; i >= 0; i--) {
        cout << levelSeq[i];
    }
    cout << "\n";

    int result2 = evaluateByReverseLevelOrder(levelNodes);
    cout << result2 << "\n";

    freeTree(root);
    return 0;
}
