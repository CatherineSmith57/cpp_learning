#include <iostream>
#include <string>
#include <stack>
#include <cctype>
#include <vector>
#include <queue>
using namespace std;

struct Node
{
    char data;
    int value;
    Node* lchild;
    Node* rchild;
    Node(char c):data(c),value(0),lchild(nullptr),rchild(nullptr){}
};

bool is_opran(char c){
    return isdigit(c) || isalpha(c);
}
bool is_greater(char op,char op1){
    return( op == '*' || op == '/' ) && ( op1 == '+' || op1 == '-');
}

int get_val(char c){
    if (isdigit(c))
    {
        return static_cast<int>(c - '0');
    }
    else return static_cast<int> (c);
}

void process(string& out,stack<char> &st,char op){
    while (!st.empty())
    {
        char op1 = st.top();
        if (is_greater(op,op1))
        {
            st.push(op);
            return;
        }
        out += op1;
        st.pop();
    }
    st.push(op);
}

string to_post(string in){
    //char c;
    string out = "";
    stack<char> st;
    for (char c : in)
    {
        if (isspace(c))
        {
            continue;
        }
        
        if (is_opran(c))
        {
            out += c;
        }
        else
        {
            //char op1 = st.top();

            if (c == '(')
            {
                st.push(c);
            }
            else if (c == ')')
            {
                char op = st.top();
                while (op != '(')
                {
                    out += op;
                    st.pop();
                    op = st.top();
                }
                st.pop();
            }
            else{
                char op = c;                
                while (!st.empty())
                {
                    char op1 = st.top();
                    if (is_greater(op,op1) || op1 == '(')
                    {
                        st.push(op);
                        break;
                    }
                    out += op1;
                    st.pop();
                }
                if (st.empty())
                {
                    st.push(op);
                }               
                }
        }
    }
    while (!st.empty())
    {
        out += st.top();
        st.pop();
    }
    
    return out;
}

Node* build_exprTree(string postexp){
    stack<Node*> st;
    for (char c : postexp)
    {
        if (is_opran(c))
        {
            Node* nn = new Node(c);
            st.push(nn);
        }
        else
        {
            Node* op = new Node(c);
            Node* r = st.top(); st.pop();
            Node* l = st.top(); st.pop();
            op->lchild = l;
            op->rchild = r;
            st.push(op);
        }
    }
    return st.empty() ? nullptr : st.top();
}

int evaluate_expr(Node* root){
    if (!root)
    {
        return 0;
    }
    int leftV = evaluate_expr(root->lchild);
    int rightV = evaluate_expr(root->rchild);
    switch (root->data)
    {
    case '+':
        return leftV + rightV;
        break;
    case '-':
        return leftV - rightV;
        break;
    case '*':
        return leftV * rightV;
        break;
    case '/':
        return leftV / rightV;
        break;
    
    default:
        return get_val(root->data);
        break;
    }
    return 0;
}

void level_order(Node* root, string &lvod , vector<Node*>& arr){
    queue<Node*> q;
    q.push(root);
    Node* cur;
    lvod = "";
    arr.clear();
    while (!q.empty())
    {
       cur = q.front(); q.pop();
       lvod += cur->data;
       arr.push_back(cur);
       if (cur->lchild) q.push(cur->lchild);
       if (cur->rchild) q.push(cur->rchild);
    }
    
}

string reverse(string in){
    string out = "";
    int end = in.length() - 1;
    for (int i = end; i >= 0; i--)
    {
        out += in[i];
    }
    return out;
}

int evaluate_levelod(vector<Node*>& in){
    int end = in.size() - 1;
    
    for (int i = end; i >= 0; i--)
    {
        Node* cur = in[i];
        int leftV = 0;
        int rightV = 0;
        if (cur->lchild)
        {
            leftV = cur->lchild->value;
        }
        if (cur->rchild)
        {
            rightV = cur->rchild->value;
        }
        switch (cur->data)
        {
        case '+':
            cur->value = leftV + rightV;
            break;
        case '-':
            cur->value = leftV - rightV;
            break;
        case '*':
            cur->value = leftV * rightV;
            break;
        case '/':
            cur->value = leftV / rightV;
            break;
        
        default:
            cur->value = get_val(cur->data);
            break;
        }
    }
    
    return in[0]->value;
}



int main(){
    //---------- fist ---------
    string expr;
    string postExpr;
    getline(cin,expr);
    postExpr = to_post(expr);    //   cout << postExpr << endl;
    Node* root;
    root = build_exprTree(postExpr);
    int res = evaluate_expr(root);
    cout << res << endl;

    //------------ second ---------
    string levelOd;
    vector<Node*> reversed_lvod;
    level_order(root,levelOd ,reversed_lvod);

    cout << reverse(levelOd) << endl;
    // ------------- third --------------
    cout << evaluate_levelod(reversed_lvod);

    return 0;
}