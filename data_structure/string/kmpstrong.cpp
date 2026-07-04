#include <iostream>
#include <vector>
using namespace std;

vector<int> Next,Nextval;
void getNext(string& t){
    int j = 0,k = -1;       //前后缀是错开的
    int len = t.length();
    Next.resize(len);
    Next[0] = -1;
    while (j < len)
    {
        if (k == -1 || t[k] == t[j])
        {
            k++;
            j++;
            Next[j] = k;
        }
        else k = Next[k];
    }
    
    
}

void getNextval(string& t){
    int j = 0,k = -1;
    int len = t.length();
    Nextval.resize(len);
    Nextval[0] = -1;
    while (j < len)
    {
        if (k == -1 || t[k] == t[j])
        {
            k++;
            j++;
            int kk = Nextval[k];
            if (kk >= 0 && t[j] == t[kk])
            {
                Nextval[j] = Nextval[kk];
            }
            else
                Nextval[j] = k;
        }
        else k = Nextval[k];
    }
    
}

void kmpCmp(string& s,string& t){
    bool f = 0;
    //------- add
    vector<int> res;
    int i = 0,j = 0;
    int len = s.length();
    int tlen = t.length();
    while (i < len)
    {
        if (j == -1 || t[j] == s[i])
        {
            j++;
            i++;
            if (j == tlen)
            {
                f = 1;
                res.push_back(i-j);
                j = 0;
            }
            
        }
        else j = Nextval[j];
    }

    if (res.empty())
    {
        cout << -1;
    }
    for (int num: res)
    {
        cout << num << " ";
    }
    
    //cout << (f ? "cmp ok" : " no !");
}

int main(){
    string s,t;
    //vector<int> res;
    cin >> s >> t;
    getNext(t);
    getNextval(t);
    kmpCmp(s,t);
}