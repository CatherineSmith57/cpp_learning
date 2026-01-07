//12.28
//
#include <iostream>
using namespace std;

int main(){
    string n;
    cin >> n;
    //string reN;
    int iniN = 0,finN = 0;
    int j = n.length() - 1;
    for (size_t i = 0; i < n.length(); i++)
    {
        // if (j >= 0 )        
        //     reN[i] = n[j];
        iniN = iniN *10 + n[i] -'0';
        finN = finN * 10 + n[j] - '0';
        --j;
    }
    if (finN % iniN == 0)
    {
        int k = finN / iniN;
        cout << iniN << '*' << k << '=' << finN;
    }
    else cout << iniN << ' ' << finN;
    
}