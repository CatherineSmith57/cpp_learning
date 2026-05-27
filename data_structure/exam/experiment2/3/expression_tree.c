#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPR_LEN 20
#define MAX_NODES 100

// 表达式二叉树节点
typedef struct ExprNode {
    char data;                // 运算符或运算数
    struct ExprNode *left;
    struct ExprNode *right;
} ExprNode;

// 栈结构 - 用于中缀转后缀
typedef struct {
    char items[MAX_EXPR_LEN];
    int top;
} CharStack;

// 栈结构 - 用于构建表达式树
typedef struct {
    ExprNode *items[MAX_NODES];
    int top;
} NodeStack;

// 队列结构 - 用于层次遍历
typedef struct {
    ExprNode *items[MAX_NODES];
    int front, rear;
} Queue;

// 初始化字符栈
void initCharStack(CharStack *s) {
    s->top = -1;
}

// 字符栈入栈
void pushChar(CharStack *s, char ch) {
    s->items[++(s->top)] = ch;
}

// 字符栈出栈
char popChar(CharStack *s) {
    return s->items[(s->top)--];
}

// 字符栈取栈顶
char peekChar(CharStack *s) {
    return s->items[s->top];
}

// 判断运算符优先级
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// 判断是否为运算符
int isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

// 创建新节点
ExprNode* createNode(char data) {
    ExprNode *node = (ExprNode*)malloc(sizeof(ExprNode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// 初始化节点栈
void initNodeStack(NodeStack *s) {
    s->top = -1;
}

// 节点栈入栈
void pushNode(NodeStack *s, ExprNode *node) {
    s->items[++(s->top)] = node;
}

// 节点栈出栈
ExprNode* popNode(NodeStack *s) {
    return s->items[(s->top)--];
}

// 中缀表达式转后缀表达式
void infixToPostfix(const char *infix, char *postfix) {
    CharStack opStack;
    initCharStack(&opStack);
    int j = 0;
    
    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        
        // 如果是运算数（数字或字母）
        if (isdigit(ch) || isalpha(ch)) {
            postfix[j++] = ch;
        }
        // 左括号入栈
        else if (ch == '(') {
            pushChar(&opStack, ch);
        }
        // 右括号：弹出直到左括号
        else if (ch == ')') {
            while (opStack.top != -1 && peekChar(&opStack) != '(') {
                postfix[j++] = popChar(&opStack);
            }
            popChar(&opStack); // 弹出 '('
        }
        // 运算符
        else if (isOperator(ch)) {
            while (opStack.top != -1 && peekChar(&opStack) != '(' && 
                   precedence(peekChar(&opStack)) >= precedence(ch)) {
                postfix[j++] = popChar(&opStack);
            }
            pushChar(&opStack, ch);
        }
    }
    
    // 弹出剩余运算符
    while (opStack.top != -1) {
        postfix[j++] = popChar(&opStack);
    }
    
    postfix[j] = '\0';
}

// 根据后缀表达式构建表达式二叉树
ExprNode* buildExprTree(const char *postfix) {
    NodeStack nodeStack;
    initNodeStack(&nodeStack);
    
    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        
        if (isdigit(ch) || isalpha(ch)) {
            // 运算数：创建节点并入栈
            pushNode(&nodeStack, createNode(ch));
        } else if (isOperator(ch)) {
            // 运算符：弹出两个运算数作为右子树和左子树
            ExprNode *right = popNode(&nodeStack);
            ExprNode *left = popNode(&nodeStack);
            ExprNode *opNode = createNode(ch);
            opNode->left = left;
            opNode->right = right;
            pushNode(&nodeStack, opNode);
        }
    }
    
    return popNode(&nodeStack);
}

// 计算表达式树的值
int evaluateExprTree(ExprNode *root) {
    if (root == NULL) return 0;
    
    // 如果是叶子节点（运算数）
    if (root->left == NULL && root->right == NULL) {
        char data = root->data;
        if (isdigit(data)) {
            return data - '0';
        } else { // 字母
            return (int)data; // 字母以其ASCII码值参与运算
        }
    }
    
    // 递归计算左右子树
    int leftVal = evaluateExprTree(root->left);
    int rightVal = evaluateExprTree(root->right);
    
    // 根据运算符计算结果
    switch (root->data) {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case '/': return leftVal / rightVal; // 整数除法
        default: return 0;
    }
}

// 初始化队列
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

// 入队
void enqueue(Queue *q, ExprNode *node) {
    q->items[q->rear++] = node;
}

// 出队
ExprNode* dequeue(Queue *q) {
    return q->items[q->front++];
}

// 判断队列是否为空
int isQueueEmpty(Queue *q) {
    return q->front == q->rear;
}

// 层次遍历并将结果存入数组
void levelOrderTraversal(ExprNode *root, char *result, int *len) {
    if (root == NULL) return;
    
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    
    *len = 0;
    
    while (!isQueueEmpty(&q)) {
        ExprNode *node = dequeue(&q);
        result[(*len)++] = node->data;
        
        if (node->left != NULL) {
            enqueue(&q, node->left);
        }
        if (node->right != NULL) {
            enqueue(&q, node->right);
        }
    }
}

// 根据后缀表达式计算表达式的值（基于栈）
int evaluatePostfix(const char *postfix) {
    // 用整数栈
    int stack[MAX_NODES];
    int top = -1;
    
    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        
        if (isdigit(ch) || isalpha(ch)) {
            // 运算数压栈
            if (isdigit(ch)) {
                stack[++top] = ch - '0';
            } else {
                stack[++top] = (int)ch; // 字母ASCII码
            }
        } else if (isOperator(ch)) {
            // 运算符：弹出两个运算数，计算结果压栈
            int rightVal = stack[top--];
            int leftVal = stack[top--];
            int result;
            
            switch (ch) {
                case '+': result = leftVal + rightVal; break;
                case '-': result = leftVal - rightVal; break;
                case '*': result = leftVal * rightVal; break;
                case '/': result = leftVal / rightVal; break;
                default: result = 0;
            }
            
            stack[++top] = result;
        }
    }
    
    return stack[top];
}

int main() {
    char infix[MAX_EXPR_LEN + 1];
    char postfix[MAX_EXPR_LEN + 1];
    char levelResult[MAX_NODES];  // 层次遍历结果
    int levelLen;
    
    // 读入表达式
    fgets(infix, MAX_EXPR_LEN + 1, stdin);
    // 去掉可能的换行符
    int len = strlen(infix);
    if (len > 0 && infix[len-1] == '\n') {
        infix[len-1] = '\0';
    }
    
    // (1) 中缀转后缀
    infixToPostfix(infix, postfix);
    
    // (2) 构建表达式二叉树
    ExprNode *root = buildExprTree(postfix);
    
    // (3) 基于表达式树计算原表达式的值
    int result1 = evaluateExprTree(root);
    printf("%d\n", result1);
    
    // (4) 层次遍历
    levelOrderTraversal(root, levelResult, &levelLen);
    
    // (5) 输出层次遍历结果的倒序
    for (int i = levelLen - 1; i >= 0; i--) {
        printf("%c", levelResult[i]);
    }
    printf("\n");
    
    // (6) 将层次遍历倒序结果作为后缀表达式（反转后得到原层次遍历序列）
    // 层次遍历倒序结果：我们先反转得到原层次遍历序列
    // 层次遍历得到的序列，其逆序不是一个合法的后缀表达式
    // 但题目要求"按照层次遍历的倒序结果，重新计算表达式的值"
    // 实际上是把层次遍历倒序结果当作后缀表达式来计算
    
    // 首先反转levelResult得到层次遍历倒序的逆序（即原层次遍历序列）
    char reversedLevel[MAX_NODES];
    for (int i = 0; i < levelLen; i++) {
        reversedLevel[i] = levelResult[levelLen - 1 - i];
    }
    reversedLevel[levelLen] = '\0';
    
    // 按照题目意思：层次遍历倒序结果 = "3aAb2 + -*/"
    // 这个序列当作为后缀表达式计算：实际上是先翻转 -> 原层次遍历
    // 然后用原层次遍历计算
    // 但"3aAb2 + -*/"作为后缀表达式计算结果应该是多少？
    // 直接按层次遍历倒序序列计算（题目示例说结果是6）
    // 它的计算方式就是把这串字符当作后缀表达式计算
    // "3aAb2 + -*/" 实际上是个后缀表达式，完全合法
    int result2 = evaluatePostfix(levelResult);
    printf("%d\n", result2);
    
    return 0;
}
