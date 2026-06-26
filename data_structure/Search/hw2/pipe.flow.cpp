#include <iostream> 
#include <string>
#include <queue>
#include <algorithm>
using namespace std;
struct Btnode
{
    int data;
    int maxflow;
    Btnode* lchild;
    Btnode* rchild;
    Btnode(int d):data(d),maxflow(0),lchild(nullptr),rchild(nullptr){}
};

Btnode* find_node(Btnode* root, int v){
    if (!root)
    {
        return nullptr;
    }
    if (root->data == v)
    {
        return root;
    }
    else {
        Btnode* getn;
        getn = find_node(root->lchild,v);
        return getn == nullptr ?  find_node(root->rchild,v) : getn;
    }
}


Btnode* build_bt(){
    int n;
    cin >> n;
    Btnode* root = nullptr;
    for (int i = 0; i < n; i++)
    {
        string f,l,r;
        cin >> f >> l >> r;
        int fd,ld,rd;
        fd = stoi(f);
        ld = l == "#" ? -1 : stoi(l);
        rd = r == "#" ? -1 : stoi(r);
        Btnode* dad = find_node(root,fd);
        Btnode* lchi = find_node(root,ld);
        Btnode* rchi = find_node(root,rd);
        // if (!dad)
        // {
        //     dad = new Btnode(fd);
        // }
        if (l != "#" && !lchi)
        {
            lchi = new Btnode(ld);
        }
        if (r != "#" && !rchi){
            rchi = new Btnode(rd);
        }
        if (!dad)
        {
            root = new Btnode(fd);
            root->maxflow = root->data;

        }
        else{
            dad->rchild = rchi;
            dad->lchild = lchi;
            if (rchi)
            {
                rchi->maxflow = dad->maxflow > rchi->data ? rchi->data : dad->maxflow;

            }
            if (lchi)
            {
                lchi->maxflow = dad->maxflow > lchi->data ? lchi->data : dad->maxflow;

            }
            
        }
    }
    return root;
}

void bfs(Btnode* root){
    queue<Btnode*> q;
    q.push(root);
    Btnode* last = root, *nlast = nullptr;
    bool tag = 0;
    int lvup = 0,lvdn = 0;
    int maxf = 0;
    while (!q.empty())
    {
        Btnode* cur = q.front(); q.pop();
        if (cur && !cur->lchild && !cur->rchild)
        {
            maxf = cur->maxflow > maxf ? cur->maxflow : maxf;
            
        }
        if (cur)
        {
            q.push(cur->lchild);
            q.push(cur->rchild);
        }
        
    }
    cout << maxf;
}

int best = 0;
vector<int> bestpath;
bool is_leaf(Btnode* root){
    return !root->lchild && !root->rchild;
}
void dfs(Btnode* root, vector<int>& path, int currentMin){
    if (!root)
    {
        return;
    }
    int memory = currentMin;
    currentMin = min(root->data,currentMin);
    path.push_back(root->data);
    if (is_leaf(root))
    {
        if (currentMin > best)
        {
            best = currentMin;
            bestpath = path;
        }
    }
    dfs(root->lchild,path,currentMin);
    dfs(root->rchild,path,currentMin);
    path.pop_back();
    if (currentMin == root->data)
    {
        currentMin = memory;
    }
    
}


int main(){
    Btnode* root = build_bt();
    dfs(root,bestpath,999);
    cout << best;
    for (int i : bestpath)
    {
        cout << i << " ";
    }
    
}