#include <iostream>
#include <queue>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

//----------------- data type ---------------------

static unsigned long long nextOrder() {             // great
    static unsigned long long x = 0;        //函数内 static 变量：只初始化一次，值会跨多次调用一直保留到程序结束
    return x++;
}

static long long parseWeightScaled(const string& s) {
    long long intPart = 0;
    long long fracPart = 0;
    int fracDigits = 0;
    bool pastDot = false;

    for (char ch : s) {
        if (ch == '.') {
            pastDot = true;
            continue;
        }
        if (ch < '0' || ch > '9') continue;
        int d = ch - '0';
        if (!pastDot) {
            intPart = intPart * 10 + d;
        } else if (fracDigits < 4) {
            fracPart = fracPart * 10 + d;
            fracDigits++;
        }
    }

    while (fracDigits < 4) {
        fracPart *= 10;
        fracDigits++;
    }
    return intPart * 10000 + fracPart;      // because fracDigits < 4
}

struct BtNode
{
    char data;
    long long weight;
    //double weight;
    char minChar;       // for new born nodes
    unsigned long long order;
    string haffc;
    BtNode* lchild;
    BtNode* rchild;
    
    //BtNode(char c,double w):data(c),weight(w),minChar(c),order(nextOrder()),haffc(""), lchild(nullptr),rchild(nullptr){}
    BtNode(char c,long long w):data(c),weight(w),minChar(c),order(nextOrder()),haffc(""), lchild(nullptr),rchild(nullptr){}

    BtNode(BtNode* lch, BtNode* rch)
        :data('\0'),        //   new born nodes just contain minChar
         weight(lch->weight + rch->weight),
         minChar((lch->minChar < rch->minChar) ? lch->minChar : rch->minChar),
         order(nextOrder()),
         haffc(""),
         lchild(lch),
         rchild(rch){}

    bool isLeaf() const { return lchild == nullptr && rchild == nullptr; }
};

struct Cmp                      // oh no i can not
{
    bool operator () (BtNode* a,BtNode* b){      // should figure out what matters most
        if (a->weight != b->weight) return a->weight > b->weight;
        //if (a->isLeaf() != b->isLeaf()) return a->isLeaf() < b->isLeaf();
        //if (a->minChar != b->minChar) 
            return a->minChar > b->minChar;
        //return a->order > b->order;
    }
};

//--------------- declare-----------------

BtNode* build_huffman_t(priority_queue<BtNode*,vector<BtNode*>,Cmp>& pq);
string decode(BtNode *root, string in);


// ------------- my func ----------------

string decode(BtNode *root, string in){
    string out = "";
    BtNode *curr = root;
    for (char c : in){
        if (c == '0') {
            curr = curr ? curr->lchild : nullptr;
        } else if (c == '1') {
            curr = curr ? curr->rchild : nullptr;
        } else {
            continue;
        }

        if (!curr) {
            curr = root;
            continue;
        }

        if (curr->isLeaf())
        {
            out += curr->data;
            curr = root;
        }
        
    }
    return out;
}

BtNode* build_huffman_t(priority_queue<BtNode*,
vector<BtNode*>,Cmp>& pq){

    while (pq.size() > 1)
    {
        BtNode* lchild;
        BtNode* rchild;
        lchild = pq.top(); pq.pop();
        rchild = pq.top(); pq.pop();
        BtNode* root = new BtNode(lchild,rchild);       //这里传参 赋值对吗
        pq.push(root);
        //cout  << ++i << " " << root->weight << endl;
    }
    return pq.empty() ? nullptr : pq.top();
}

int main(){
    //  first input for building haffman tree----- encoding
    int n;
    cin >> n;
    priority_queue<BtNode*,vector<BtNode*>,Cmp> pq;
    for (int i = 0; i < n; i++)
    {
        char c, colon;
        string wstr;
        cin >> c >> colon >> wstr;
        long long w = parseWeightScaled(wstr);      //acuravy problem

        BtNode* nn = new BtNode(c, w);
        pq.push(nn);
    }
    BtNode* root = build_huffman_t(pq);

    //  second input for decoding 
    ifstream fin("in.txt");
    ofstream fout("out.txt");
    string in;
    while (getline(fin,in))
    {
        if (in != "")
        {
            fout << decode(root, in) << endl;
        }       
    }
    
}
