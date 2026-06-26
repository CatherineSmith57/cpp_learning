#include <bits/stdc++.h>
using namespace std;

/*
【问题描述】
从标准输入读取若干整数（允许重复）、待删除整数 x 和待查找整数 y；
构建结点包含数据值与重复出现次数的二叉排序树。

依次完成以下操作：
1. 按二叉树括号表示法输出原树；
2. 删除一个 x 后输出树的中序遍历序列；
3. 在该中序序列中对 y 执行二分查找，并输出查找比较次数（无论成功与否）。

【输入形式】
从键盘输入三行数据：
第一行为若干以空格分隔的整数（可重复），
第二行输入待删除整数 x，
第三行输入待二分查找的整数 y。

【输出形式】
按要求输出三行内容：
第一行输出初始二叉排序树的括号表示法，
第二行输出删除元素 x 后的树的中序遍历序列，
第三行输出对 y 进行二分查找的比较次数。

【说明】
1. 二叉排序树的构造方法可自行选择。
2. 中序遍历序列仅输出结点数据值，不输出重复次数。
3. 删除整数 x 时：若 x 重复出现，则次数减 1；若只出现一次，则直接删除对应结点。
*/

struct Node {
    int val;
    int cnt;
    Node *left, *right;

    Node(int v) : val(v), cnt(1), left(nullptr), right(nullptr) {}
};

Node* root = nullptr;
vector<int> seq;   // 删除 x 后的中序序列

// ========== 输入 ==========
vector<int> readFirstLineNumbers() {
    string line;
    getline(cin, line);
    while (line.size() == 0 && cin.good()) {
        getline(cin, line);
    }

    stringstream ss(line);
    vector<int> nums;
    int x;
    while (ss >> x) nums.push_back(x);
    return nums;
}

// ========== BST 基础操作 ==========
void insertNode(Node*& p, int x) {
    // TODO: 按二叉排序树规则插入结点
    // 若 x 已存在，则 cnt++
    if (!p) {
        p = new Node(x);
        return;
    }
    if (x < p->val) {
        insertNode(p->left, x);
    } else if (x > p->val) {
        insertNode(p->right, x);
    } else {
        p->cnt++;
    }
}

void buildTree(const vector<int>& nums) {
    for (int x : nums) insertNode(root, x);
}

void extractMin(Node*& p, int& val, int& cnt) {
    // 取出当前子树中最小结点，并把这个结点从树里完整摘掉
    if (!p) return;
    
    if (!p->left) {
        val = p->val;
        cnt = p->cnt;        
        Node* q = p;
        p = p->right;
        delete q;
        return;
    }
    extractMin(p->left, val, cnt);
}

void extractMax(Node* &root,int& val,int& cnt){
    if (!root)
    {
        return;
    }
    if (!root->right)
    {
        val = root->val;
        cnt = root->cnt;
        Node* temp = root;
        root = root->left;
        delete temp;

    }
    
}

void deleteOne(Node*& p, int x) {
    // TODO: 删除一个 x
    // 1. 若 cnt > 1，则只减 cnt
    // 2. 若 cnt == 1，则按 BST 删除结点
    // 3. 若不存在，则不处理
    if (!p) return;
    if (x < p->val) {
        deleteOne(p->left, x);
    } else if (x > p->val) {
        deleteOne(p->right, x);
    } else {
        if (p->cnt > 1) {
            p->cnt--;
            return;
        }
        if (!p->left && !p->right) {
            delete p;
            p = nullptr;
        } else if (p->right) {
            int sv = 0, sc = 0;
            extractMin(p->right, sv, sc);
            p->val = sv;
            p->cnt = sc;
        }
         else {
            int sv = 0, sc = 0;
            extractMax(p->left, sv, sc);
            p->val = sv;
            p->cnt = sc;
        }
    }  
}

void inorderCollect(Node* p, vector<int>& out) {
    // TODO: 中序遍历，只收集数据值，不展开重复次数
    if (!p) return;
    inorderCollect(p->left, out);
    out.push_back(p->val);
    inorderCollect(p->right, out);
}

string toBracketForm(Node* p) {
    // TODO: 按题目要求输出括号表示法
    // 当前先给出一个可读的占位版本，方便你后续替换
    if (!p) return "";

    string left = toBracketForm(p->left);
    string right = toBracketForm(p->right);

    string res = to_string(p->val) + "|" + to_string(p->cnt);
    if (!left.empty() || !right.empty()) {
        res += "(";
        res += left;
        res += ",";
        res += right;
        res += ")";
    }
    return res;
}

// ========== 查找 ==========
int binarySearchComparisons(const vector<int>& a, int target) {
    // TODO: 在有序序列中执行二分查找，返回比较次数
    int l = 0, r = (int)a.size() - 1;
    int cnt = 0;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        ++cnt;
        if (a[mid] == target) return cnt;
        if (a[mid] < target) l = mid + 1;
        else r = mid - 1;
    }
    return cnt;
}

// ========== 主流程 ==========
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> nums = readFirstLineNumbers();

    int x, y;
    cin >> x >> y;

    buildTree(nums);

    // 第一行：原树括号表示法
    cout << toBracketForm(root) << '\n';

    // 第二行：删除 x 后的中序遍历序列
    deleteOne(root, x);
    seq.clear();
    inorderCollect(root, seq);
    for (size_t i = 0; i < seq.size(); ++i) {
        if (i) cout << ' ';
        cout << seq[i];
    }
    cout << '\n';

    // 第三行：二分查找比较次数
    cout << binarySearchComparisons(seq, y) << '\n';

    return 0;
}
