#include <iostream>
using namespace std;
int n,m,tree[101] = {0};
int main(){
    int i,x,y,root,maxroot,sum = 0,j,Max = 0;
    cin >> n >> m;
    for ( i = 1; i <= m; i++)
    {
       cin >> x >> y;
       tree[y] = x;  // y's dad is x
    }
    for ( i = 1; i <= n; i++)
    {
        if (tree[i] == 0)
        {
            root = i; break;
        }
    }
    for ( i = 1; i <= n; i++)
    {
        sum = 0;
        for (j = 1;j <= n; j++)
            if (tree[j] == i) sum++;
        if(sum > Max)
        {
            maxroot = i;
            Max = sum;
        }
    }
    cout << " root: " <<  root << endl;
    cout << " maxroot : " <<  maxroot << endl;
    for ( i = 0; i <= n; i++)
    {
        if (tree[i] == maxroot)
        {
            cout << i << " ";
        }
        
    }
    
}