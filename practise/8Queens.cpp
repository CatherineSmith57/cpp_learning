#include <iostream>
using namespace std;

int q[14][14] = {0}; // q[i][j] = 1 means there is a queen at row i and column j
int settled[14] = {0}; 
//int row[14] = {0}; // record if row has been settled
int col[14] = {0}; // record if column has been settled
int diag2[27] = {0}; // record if anti-diagonal has been settled
int diag1[27] = {0}; // record if diagonal has been settled
int cnt = 0;
int flag = 0;
int n;

void show(int n){
    if(flag < 3)
    {
        for (int i = 1; i <= n; i++)
            cout << settled[i] << " ";
        flag++;
        cout << endl;
    }
}


void dfs(int rowNum){
    if (rowNum > n) //
        {
            show(n);
            cnt++;
            return;
        }
    for (int i = rowNum; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (!col[j] && !diag1[n+i-j] && !diag2[i+j])
            {
                settled[i] = j;
                diag1[n+i-j] = 1;
                diag2[i+j] = 1;
                col[j] = 1;
                dfs(rowNum + 1);
                settled[i] = 0;
                diag1[n+i-j] = 0;
                diag2[i+j] = 0;
                col[j] = 0;
            }
        }
        if (!settled[i]) return; // if row i is not settled, return directly, no need to try next row
        
    }
    
}

int main(){
    cin >> n;
    dfs(1);
    cout << cnt;
    return 0;
}