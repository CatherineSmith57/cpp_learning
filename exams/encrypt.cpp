// Encryption only for xiaoxie letters

#include <iostream>
#include <string>
using namespace std;
int cal[26] = {0};
int main (){
    string key;
    getline(cin, key);
    char model1[26] = {0};
    int j = 0 ;
    // insert only once
    for (char i : key)
    {   if (i != ' ')
        {
            int idx = i - 'a';
            if(cal[idx] == 0)
            {
                model1[j] = i;
                ++j;
            }
            cal[idx] ++;
        }
        
    }
    char ch = 'z';
    //有个自动排序的链表就好了
    //insert others
    while (j < 26)
    {
        int idx = ch - 'a';
        if (cal[idx] == 0)
        {
            model1[j] = ch;
            j++;

        }
        ch -- ;
    }
    
    // encrypt
    for (char &i : key)
    {
        if (i != ' ')
        {
            int idx = i - 'a';
            i = model1[idx];
        }
    }
    cout << key;
    return 0 ;
    
}