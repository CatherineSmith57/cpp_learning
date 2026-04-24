#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

int Next[50000];
void getNext(string t){
    Next[0] = -1;
    int j = 0;
    int k = -1;
    while (j < t.length())
    {
        if (k == -1 || t[j] == t[k])
        {
            j++;
            k++;
            Next[j] = k;
        }
        else k = Next[k];
    }
    
}

int main(){
    ifstream fin("in.txt");
    string s2 ,s1;
    int prefix[50000];
    getline(fin,s1);
    getline(fin,s2);
    getNext(s1);
    int i = 0;
    int j = 0;
    int m = s2.length();
    int n = s1.length();
    while (i < m && j < n)
    {
        if (j == -1 || s2[i] == s1[j])
        {
            i++;
            j++;
            prefix[i] = j;
        }
        else j = Next[j];
    }
    if (prefix[m])    
    {for (int k = m - prefix[m]; k < m; k++)
    {
        cout << s2[k];
    }
    
    cout << " " << prefix[m];}
    else cout << 0;
}