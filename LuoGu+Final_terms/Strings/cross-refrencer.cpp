//12.26
/*"交叉引用生成器"（cross-refrencer）是指具有如下功能的程序：
对输入的一篇文档，统计出现的所有单词及其所在行号。将其结果以规定格式输出。*/
// second 12.27
// I rewrite it on 2026.01.04  correct:4/5


// first AI done
// second done by me 
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <string>
#include <cctype>
using namespace std;

bool is_alpha(char c)
{
    if(c-'a' >= 0 && c-'z' <=0 || c-'A' >=0 && c-'Z' <= 0)
        return 1;
    else return 0;
}

string process(string raw_word) //delete biaodian 
//就是不行 卡一个数据点 找不到是什么 测试了第一个字符也没用 即不放在里面了
{
    size_t len = raw_word.length();
    char last = raw_word[--len];
    
    
    while (last == '.' || last == ',' || last == ':' || last == ';'
         || last == '\'' || last == '"' || last == '?' || last == '!' )
    {
        last = raw_word[--len];
    }
    
    return raw_word.substr(0,len+1);
}

bool is_processedWord_valid( string word )
{
    if (word == "a" || word == "an" || word == "the" || word == "and" )
        return 0;
    size_t len = word.length();
    for (size_t i = 0; i < len; i++)
    {
        
        if (is_alpha(word[i]) || word[i] - '-' == 0) continue;
        else return 0;
        
    }
    return 1;
}

int main(){
    ifstream fin("crossin.txt");
    map<string , set<int>> box;
    string strLine;
    int lineN = 1;
    while (getline(fin,strLine))
    {
        istringstream istr(strLine);
        string rawWord;
        while (istr >> rawWord)
        {
            string processedWord = process(rawWord);
            if (is_processedWord_valid(processedWord))
            {
                box[processedWord].insert(lineN);
            }
            
        }
        ++lineN;
    }
    ofstream fout("crossout.txt");
    for (auto i : box)
    {
        auto word = i.first;
        auto lines = i.second;
        fout << word << ':' ;
        bool f = 0;
        for (auto j : lines)
        {
            if (f) fout << ',';
            f = 1;
            fout << j;
        }
        fout << '\n';
    }
    fin.close();
    fout.close();
}