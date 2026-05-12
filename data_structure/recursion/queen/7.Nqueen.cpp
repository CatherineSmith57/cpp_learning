#include <fstream>
#include <iostream>
using namespace std;

int cnt,N;
void queen(int r);
bool seized_r[1001] = {0};
bool seized_c[1001] = {0};
bool diag_p[1001] = {0};
bool diag_n[1001] = {0};
class Solution{
public:
    int totalNQueens(int n){


        queen(1);
        return cnt;
    }
};

void queen(int r){
    if (r > N+1)
    {
        return;
    }
    if (r == N+1)
    {
        cnt++;
        return;
    }
    seized_r[r] = 1;

    for (int c = 1; c <= N; c++)
    {
        if (!seized_c[c] && !diag_p[r-c+N] && !diag_n[r+c+N])
        {
            seized_c[c] = 1;
            diag_p[r-c+N] = 1;
            diag_n[r+c+N] = 1;
            queen(r+1);
            seized_c[c] = 0;
            diag_p[r-c+N] = 0;
            diag_n[r+c+N] = 0;
            seized_r[r] = 0;         //trace back
        }
                
        
    }
    
    
}

int main(){
    Solution solu;
    ifstream fin("in.txt");
    if (fin.fail()) cout << " !";
    fin >> N;
    cout << solu.totalNQueens(N);
}