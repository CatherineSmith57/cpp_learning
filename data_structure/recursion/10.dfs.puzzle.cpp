#include <iostream>
using namespace std;
int n,m;
int mg[1000][1000];
int direction[4][2] = 
{
    {-1,0},
    {0,1},
    {1,0},
    {0,-1}
};
int cnt = 0;
bool dfs(int x,int y){
    if (x == n-1 && y == m-1)
    {
        cnt++;
        return 1;
    }
    for (int i = 0; i < 3; i++)
    {
        int xx, yy;
        xx = x + direction[i][0];
        yy = y + direction[i][1];
        if (xx >= 0 && xx < n && yy >= 0 && yy < n && !mg[xx][yy])
        {
            mg[xx][yy] = 2;
            bool f = dfs(xx,yy);
            if (f)
            {
                cnt++;
                return 1;
            }
            mg[xx][yy] = 0;

        }
        
    }
    return 0;
}
int main(){
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> mg[i][j];
        }
    }
    mg[0][0] = 2;
    if (dfs(0,0))
    {
        cout << cnt;
    }
    else cout << -1;
    
}