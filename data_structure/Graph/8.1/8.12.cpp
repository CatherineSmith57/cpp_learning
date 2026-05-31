
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct BtNode {
    int data;
    BtNode* lchild;
    BtNode* rchild;
    BtNode(int v) : data(v), lchild(nullptr), rchild(nullptr) {}
    
};

struct PathResult {
    vector<int> path;
    long long sum;
    void clear_(){
        path.clear();
        sum = 0;
    }
    void pop_(int x){
        
        path.pop_back();
        sum -= x;
    }
};

BtNode* build_tree(){
    int n;
    cin >> n;

    BtNode* nodes[1002] = {nullptr};
    BtNode* root;
    for (int i = 0; i < n; i++)
    {
        string vv,ll,rr;
        cin >> vv >> ll >> rr;
        int v,l = 0,r = 0;
        BtNode *nv, *nl = nullptr,*nr = nullptr;
        if (vv != "#")
        {
            v = stoi(vv);
            //cout << v << endl;
        }
        if (ll != "#")
        {
            l = stoi(ll);
            //cout << l << endl;
        }
        if (rr != "#")
        {
            r = stoi(rr);
            //cout << r << endl;
        }
        

        if (!nodes[v])
        {
            nodes[v] =new BtNode(v);
        }
        if (l && !nodes[l])
        {
            nodes[l] =new BtNode(l);
        }
        if (r && !nodes[r])
        {
            nodes[r] =new BtNode(r);
        }
        nodes[v]->lchild = nodes[l];
        nodes[v]->rchild = nodes[r];

        if (i == 0)
        {
            root = nodes[v];
        }
        
    }
    return root;
}
vector<PathResult> res;
void find_path(BtNode* root,PathResult& Path){
    if (!root)
    {
        return;
    }
    
    Path.sum += root->data;
    Path.path.push_back(root->data);
    if (!root->lchild && !root->rchild)
    {
        res.push_back(Path);
        Path.pop_(root->data);
        return ;
    }
    
    find_path(root->lchild,Path);
    find_path(root->rchild,Path);
    Path.pop_(root->data);
}

void print(){
    if (res.empty())
    {
        cout << "No Leaf";
        return ;
    }
    
    for (auto i : res)
    {
        cout << "路径:" ;
        for (int j : i.path)
        {
            cout << " " << j ;
        }
        cout << endl;
        cout << "路径和: " << i.sum;
        cout << endl;
    }
    
}

int main() {
    BtNode* root = build_tree();
    PathResult path;
    path.clear_();

    find_path(root,path);
    print();
    return 0;
}
