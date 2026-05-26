#include <iostream>
#include  <string>

using namespace std;
int g[1001][1001];
int main( )
{


    int n,m,t1,t2;
    cin >> n >> m >> t1 >> t2;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> g[i][j];
        }
        
    }
    int row = n / t1;
    int col = m / t2;
    int sum = 0;
    int istart = 0, jstart = 0;
    int cnt = 0;
    int sheets = n*m / t1 / t2;
    while (cnt < sheets)
    {
        int result = 0;
        //cout << ~result;
        int iend = istart + t1 - 1;
        int jend = jstart + t2 - 1;
        for (int i = istart; i <= iend; i++)
        {
            for (int j = jstart; j <= jend; j++)
            {
                
                result = (result & (~g[i][j])) | ((~result) & g[i][j]);
                //cout << result << endl;
            }
        }
        
        sum += result;

        if ( jstart + t2 == m)
        {
            istart += t1;
        }
        if (jstart + t2 == m)
        {
            jstart = 0;
        }
        else jstart += t2;
        cnt++;
    }
    

    
    cout << sum;

    
    
    return 0;
}