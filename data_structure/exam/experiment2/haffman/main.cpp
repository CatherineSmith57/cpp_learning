#include <iostream>
#include <queue>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct BtNode
{
    char data;
    double weight;
    string haffc;
    BtNode* lchild;
    BtNode* rchild;
    BtNode(char c,int w):data(c),weight(w),haffc(""), lchild(nullptr),rchild(nullptr){}
    bool operator < (BtNode* other){
        return this->weight > other->weight;
    }                      //???
};

struct Cmp                      // oh no i can not
{
    
};



string encode_huffman(BtNode* root,int z){
    if (!root)
    {
        return "";
    }
    root->haffc = 
}


void encode_entry(BtNode* root){

}

string decode(string in){

}

BtNode* build_huffman_t(priority_queue<BtNode*,vector<BtNode*>,BtNode>& pq){
    BtNode *root = nullptr;                            // how to use priority queue to build a huffman tree?
    while (!pq.empty())
    {
        
    }
    return root;
}

int main(){
    //  first input for building haffman tree----- encoding
    int n;
    cin >> n;
    priority_queue<BtNode*,vector<BtNode*>,BtNode> pq;
    for (int i = 0; i < n; i++)
    {
        string strin;
        int w;
        char c;           // how to process input data in an elegant way ???
        cin >> strin;
        c = strin[0];
        int sub_len = strin.length() - 2;
        istringstream in(strin.substr(2,sub_len));
        in >> w;
        BtNode* nn = new BtNode(c,w);
        pq.push(nn);
    }
    BtNode* root = build_huffman_t(pq);
    encode_entry(root);

    //  second input for decoding 
    ifstream fin("in.txt");
    ofstream fout("out.txt");
    string in;
    while (getline(fin,in))
    {
        fout << decode(in);
    }
    
}