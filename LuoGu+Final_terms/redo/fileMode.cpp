//2026.1.5
// about 1h +20min
/*【样例输入1】

键盘输入的字符串为：

zh[^ae]ng
假设string.in的内容为：


Zhing ying ju zhu zai ZhongGuo. 
Ta zheng zai du gao zhong.
Bie ren dou jia ta xiao zhang.
【样例输出1】
string.out的内容为：


1:Zhing,Zhong
2:zhong*/

#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

char changeCapital(char& c)
{
    if (c - 'A' >=0 && c - 'Z' <= 0)
    {
        return c + 32;
    }
    
    return c;
}

bool compare(string& comp_str,string& raw_sub,string& diff_letters){
    int len_dif = diff_letters.length();
    int len_raw = raw_sub.length();
    //cout << raw_sub << '\n';
    for (size_t i = 0; i < len_raw; i++)
    {
        if (comp_str[i] != '#' )
        {
            if ( changeCapital(comp_str[i]) !=  changeCapital(raw_sub[i])) return 0;
            else continue;
        }
        else{
            for (size_t j = 0; j < len_dif; j++)
            {
                //cout << changeCapital(comp_str[i]) << " " << changeCapital(diff_letters[j]);
                if ( changeCapital(raw_sub[i])  == changeCapital(diff_letters[j]) ) return 0;
                else continue;
                
            }
            
        }
    }
    return 1;
}




int main(){
    string raw_comp_str, comp_str;
    cin >> raw_comp_str;
    int raw_len_comp = raw_comp_str.length();
    int i1 = -1,i2 = -1;
    map<int,vector<string>> box;
    static string diff_letters = "";
    for (size_t i = 0; i < raw_len_comp; i++)
    {
        if (raw_comp_str[i] == '[') i1 = i;
        if (raw_comp_str[i] == ']') {i2 = i; break;}
        
    }
    if (i1 == -1)
    {
        comp_str = raw_comp_str;

    }
    else 
    {
        comp_str = raw_comp_str.substr(0,i1) + "#" + raw_comp_str.substr(i2 + 1);
        diff_letters = raw_comp_str.substr(i1+2,i2 - i1 - 2);
    }
    

    ifstream fin("string.in");
    string Line;
    int lineNum = 1;
    
    //cout << comp_str << " " << diff_letters << endl;
    while (getline(fin,Line))
    {
        istringstream iline(Line);
        string raw_word;
        while (iline >> raw_word)
        {
            int len = raw_word.length() - comp_str.length();
            if (len >= 0)            
                for (size_t i = 0; i <= len; i++)
                {
                    string raw_sub = raw_word.substr(i,comp_str.length());
                    if (compare(comp_str,raw_sub,diff_letters)) box[lineNum].push_back(raw_sub);
    
                }
        }
        ++lineNum;
    }
    ofstream fout("string.out");
    //map<int,vector<string>> box;
    //for (map<int,vector<string>>::iterator it : box)
    map<int,vector<string>>::iterator it = box.begin();
    for ( ; it != box.end(); it++)
    {
        int ln = (*it).first;
        vector<string> strbox = (*it).second;
        fout << ln << ':';
        bool f = 0;
        for (auto i : strbox)
        {
            if (f)
            {
                fout << ',';
            }
            f = 1;
            fout << i;
        }
        fout << '\n';
    }
    
    // for (auto it : box)
    // {
    //     auto ln = it.first;
    //     auto strbox = it.second;
    //     fout << ln << ':';
    //     bool f = 0;
    //     for (auto i : strbox)
    //     {
    //         if (f)
    //         {
    //             fout << ',';
    //         }
    //         f = 1;
    //         fout << i;
    //     }
    //     fout << '\n';
    // }
    
    fin.close();
    fout.close();
    
}