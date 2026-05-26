#include<bits/stdc++.h> 
using namespace std;
int a[10000002];
int visited[256] = {0}; 
int main(){
    //cout << sizeof(visited);
    int n,m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    
    for (int i = 1; i <= m; i++)
    {
        int l;
        cin >> l;
        
        queue<int> q;
        int sum = 0;        //total
        int cnt = 0;        //single
        int front = 1;
        int f = 0;
        int j = 1;
        for (; j <= l; j++){       // ini
            q.push(a[j]);
            if (!visited[a[j]])
            {
                cnt++;
            }
            visited[a[j]]++;
        }

        sum += cnt;
        q.pop();
        visited[a[front]]--;
        
        if (!visited[a[front]])
        {
            cnt--;
        }
        front++;

        while (j <= n)
        {
            q.push(a[j]);
            if (!visited[a[j]])
            {
                cnt++;
                
            }
            visited[a[j]]++;
            sum += cnt;
            q.pop();
            visited[a[front]]--;
            
            if (!visited[a[front]])
            {
                cnt--;
            }
            front++;
            j++;
        }
        

        cout << sum << endl;
        memset(visited,0,sizeof(visited));
    }
    
}