//12.26
//口算练习题
#include <iostream>
#include <string>
#include <sstream>
using namespace std;
int main(){
    string str,cn1 ,cn2;
    // n1 = 0, n2 = 0;
    int n;
    cin >> n;
    char mode;
    bool flag = 0;
    for (size_t i = 0; i < n; i++)
    {
        getline(cin , str);
        istringstream line(str);
        int cnt = 0;
        while (getline(line,str,' '))
        {
            if (str == "a")
                mode = '+' , flag = 1;
            else if (str == "b")
                mode = '-' , flag = 1;
            else if (str == "c")
                mode = '*' , flag = 1;    
            else{
                cnt++;
                if (cnt == 1)
                {
                    cn1 = str;
                }
                if (cnt == 2)
                {
                    cn2 = str;
                }
            }
        }
        char num[18];
        string result;
        int j = 0;
        int x = 0;
        int j1 = cn1.length() - 1;
        int j2 = cn2.length() - 1;
        while (j < cn1.length() && j < cn2.length())
        {
            int n1 = cn1[j1] - '0';
            int n2 = cn2[j2] - '0';
            num[j] =  (n1 + n2) % 10 + x + '0';
            x = (n1 + n2) / 10;
            ++j; --j1; --j2;
        }
        
        if (j1 == 0)
        {
            while (j2 != 0)
            {
                num[j] = cn2[j2] + x;
                ++j; --j2;
                x = 0;
            }
        }
        if (j2 == 0)
        {
            while (j1 != 0)
            {
                num[j] = cn1[j1] + x;
                ++j; --j1;
                x = 0;
            }
        }
        
        

        string leng = cn1 + cn2 + mode + result;
        cout << cn1 << mode << cn2 ;
        for (size_t k = --j; k >= 0; k--)
        {
            cout << num[k];
        }
        cout << endl;
        cout << sizeof(leng) << endl;
    
    }
}