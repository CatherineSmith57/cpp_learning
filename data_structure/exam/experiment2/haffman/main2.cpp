#include <iostream>
#include <queue>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;




//----------------- data type ---------------------
int get_order();        // specific declare

struct BtNode
{
    char data;
    //long long weight;
    double weight;
    //char minChar;       // for new born nodes
    int order;
    string haffc;
    BtNode* lchild;
    BtNode* rchild;
    
    BtNode(char c,double w):data(c),weight(w),order(get_order()), haffc(""), lchild(nullptr),rchild(nullptr){}
    //BtNode(char c,long long w):data(c),weight(w),minChar(c),order(nextOrder()),haffc(""), lchild(nullptr),rchild(nullptr){}

    BtNode(BtNode* lch, BtNode* rch)
        :data((lch->data < rch->data) ? lch->data : rch->data),        //   new born nodes just contain minChar
         weight(lch->weight + rch->weight),
         //minChar((lch->minChar < rch->minChar) ? lch->minChar : rch->minChar),
         order(get_order()),
         haffc(""),
         lchild(lch),
         rchild(rch){}

    bool isLeaf() const { return lchild == nullptr && rchild == nullptr; }
};

struct Cmp     // oh no i can not  // !!!!!!!  THE MOST IMPORTANT PART !!!!!!!
{
    bool operator () (BtNode* a,BtNode* b){      // should figure out what matters most
        if (a->weight != b->weight) return a->weight > b->weight;
        if (a->isLeaf() != b->isLeaf()) return a->isLeaf() < b->isLeaf();       // it counts
        if (a->data != b->data) return a->data > b->data;                       // counts
        return a->order > b->order;                                         // it counts
    }
};

//--------------- declare-----------------

BtNode* build_huffman_t(priority_queue<BtNode*,vector<BtNode*>,Cmp>& pq);
string decode(BtNode *root, string in);


// ------------- my func ----------------

int get_order(){
    static int x = 0;
    return x++;
}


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
        double wstr;
        cin >> c >> colon >> wstr;
        BtNode* nn = new BtNode(c, wstr);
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
