/*14. 表达式树求值
表达式树求值
一、问题描述
给定一个表达式树，求表达式的值。表达式树中叶子节点是整数，内部节点是运算符（+、-、*、/）。

输入格式：每行表示一个节点，格式为"id type value left right"，id为节点编号，type为0（数字）或1（运算符），value为数字值或运算符字符，left和right为左右子节点编号（-1表示无）。

二、输入形式
第一行输入一个正整数n，表示节点数量。
接下来n行，每行描述一个节点。

三、输出形式
输出一个整数，表示表达式的值。除法为整数除法，向零取整。

四、样例输入

5
0 0 3 -1 -1
1 0 4 -1 -1
2 1 + 0 1
3 0 2 -1 -1
4 1 * 2 3
五、样例输出

14
六、样例说明
表达式树结构：

      *
     / \
    +   2
   / \
  3   4
计算过程：(3 + 4) * 2 = 14

七、评分标准
共8个测试用例。

八、类库使用要求
可以使用数组存储节点。*/


#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node {
    int type;
    long long number;
    char op;
    int left;
    int right;
};

long long calculate(int root, const vector<Node>& tree) {
    const Node& node = tree[root];

    if (node.type == 0) {
        return node.number;
    }

    long long leftValue = calculate(node.left, tree);
    long long rightValue = calculate(node.right, tree);

    if (node.op == '+') {
        return leftValue + rightValue;
    }

    if (node.op == '-') {
        return leftValue - rightValue;
    }

    if (node.op == '*') {
        return leftValue * rightValue;
    }

    return leftValue / rightValue;
}

int main() {
    int n;
    cin >> n;

    vector<Node> tree(n);
    vector<bool> isChild(n, false);

    for (int i = 0; i < n; i++) {
        int id, type, left, right;
        string value;

        cin >> id >> type >> value >> left >> right;

        tree[id].type = type;
        tree[id].left = left;
        tree[id].right = right;

        if (type == 0) {
            tree[id].number = stoll(value);
        } else {
            tree[id].op = value[0];
        }

        if (left != -1) {
            isChild[left] = true;
        }

        if (right != -1) {
            isChild[right] = true;
        }
    }

    int root = -1;

    for (int i = 0; i < n; i++) {
        if (!isChild[i]) {
            root = i;
            break;
        }
    }

    cout << calculate(root, tree);

    return 0;
}