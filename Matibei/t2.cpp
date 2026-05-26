#include <iostream>
#include  <string>

using namespace std;
int cnt[1001] = {0};
int main( )
{

    int m,n;
    cin >> n >> m;
    string names[1001],cue[1001];
    
    for (int i = 0; i < n; i++)
    {
        cin >> names[i];
    }
    for (int i = 0; i < m; i++)
    {
        cin >> cue[i];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            int len = cue[j].length();
            string sub = names[i].substr(0,len);
            if (sub == cue[j])
            {
                cnt[i]++;
            }
            
        }
        
    }
    for (int i = 0; i < n; i++)
    {
        cout << cnt[i] << " ";
    }
    
    return 0;
}