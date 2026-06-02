#include <fstream>
#include <vector>
using namespace std;

int m , n ,N;

struct MNode
{
    int row;
    int col;
    int data;
    MNode(){}
    MNode(int r,int c,int d):row(r),col(c),data(d){}
};

vector<MNode> trans(vector<MNode> M){
    vector<int> col_num(n,0);
    for (MNode i : M)
    {
        col_num[i.col]++;
    }
    vector<int> rowStart(n,0);              // quirky 按位就坐
    for (int col = 1; col < n; col++)
    {
        rowStart[col] = rowStart[col-1] + col_num[col-1];
    }
    
    vector<MNode> T(N);
    for (MNode i : M){
        T[rowStart[i.col]] = MNode(i.col,i.row,i.data);
        rowStart[i.col]++;
    }
    return T;
}
int main(){
    ifstream fin("in.txt");
    ofstream fout("abc.out");
    fin >> m >> n >> N;
    vector<MNode> M;
    for (int i = 0; i < N; i++)
    {
        int r, c, d;
        fin >> r >> c >> d;
        M.push_back(MNode(r,c,d));
    }
    vector<MNode> T = trans(M);
    fout << n << " " << m  << " " << N << endl;
    for (MNode i : T)
    {
        fout << i.row << " " << i.col << " " << i.data << endl;
    }
    return 0;
}