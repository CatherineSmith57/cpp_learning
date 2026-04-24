#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <stack>
using namespace std;

int Next[100];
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
    string s ,t;
    getline(fin,s);
    getline(fin,t);
    if (t == "")
    {
        cout << 0;
        return 1;
    }
    
    getNext(t);
    int i = 0;
    int j = 0;
    int m = s.length(), n = t.length();
    while (i < m && j < n)
    {
        if (j == -1 || s[i] == t[j])
        {
            i++;
            j++;
        }
        else{
            j = Next[j];
        }
    }
    if (j == n)
    {
        cout << i - j;
    }
    else cout << -1;
    return 0;
}