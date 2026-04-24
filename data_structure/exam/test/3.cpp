#include <iostream>
#include <vector>
using namespace std;
int main(){
    int n;
    cin >> n;
    vector<vector<int>> triangle(n);
    int j = 0;
    triangle[0].push_back(1);
    for (int i = 1; i < n; i++)
    {
        j = 0;
        triangle[i].push_back(1);
        j++;
        while (j < i)
        {
            
            triangle[i].push_back(triangle[i-1][j] + triangle[i-1][j-1]);
            j++;
        }
        triangle[i].push_back(1);
        

    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < i+1; j++)
        {
            cout << triangle[i][j] << " ";
        }
        cout << "\n";
    }
    return 0;
}