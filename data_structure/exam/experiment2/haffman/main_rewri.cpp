#include <iostream>
#include <queue>
#include <fstream>
#include <sstream>
using namespace std;


int get_order(){
    static int x = 0;
    return x++;
}

struct BtNode
{
    char data;
    double weight;
    int order;
    BtNode* lchild;
    BtNode* rchild;

    BtNode(char c,double w):
        data(c),
        weight(w),
        order(get_order()),
        lchild(nullptr),
        rchild(nullptr){}

    BtNode(BtNode* lchi,BtNode* rchi):
        data(lchi->data < rchi->data ? lchi->data : rchi->data),
        weight(lchi->weight + rchi->weight),
        order(get_order()),
        lchild(lchi),
        rchild(rchi){}

    bool is_leaf(){return !lchild && !rchild;}
};

struct Cmp
{
    bool operator() (BtNode* a, BtNode* b) const {
        if (a->weight != b->weight) return a->weight > b->weight;
        if (a->is_leaf() != b->is_leaf()) return a->is_leaf() < b->is_leaf();
        if (a->data != b->data) return a->data > b->data;        
        return a->order > b->order;  
    }
};



BtNode* build_huffmanBt(priority_queue<BtNode*,vector<BtNode*>,Cmp> q){

    while (q.size() > 1)
    {
        BtNode* lchi = q.top(); q.pop();
        BtNode* rchi = q.top(); q.pop();
        BtNode* dad = new BtNode(lchi,rchi);
        q.push(dad);

    }
    return q.empty() ? nullptr : q.top();
    
}

string decode(BtNode* root, const string in){

    string out = "";
    BtNode* cur = root;
    for (char c : in)
    {
        if (c == '0')
        {
            cur = cur->lchild;
        }
        else if (c == '1')
        {
            cur = cur->rchild;
        }
        else {
            cerr << " wrong sign !" << endl;
        }

        if (!cur)
        {
            cerr << " empty pointer !" << endl;
        }
        
        if (cur->is_leaf())
        {
            out += cur->data;
            cur = root;
        }
        
    }
    
    return out;
}

int main(){
    int n;
    cin >> n;
    priority_queue<BtNode*,vector<BtNode*>,Cmp> q;
    for (int i = 0; i < n; i++)
    {
        char c, y;
        double w;
        cin >> c >> y >> w;
        BtNode* nn = new BtNode(c,w);
        q.push(nn);
    }
    BtNode* root = build_huffmanBt(q);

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
    return 0;   
}