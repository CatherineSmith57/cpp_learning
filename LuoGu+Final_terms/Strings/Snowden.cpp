//12.27
//Snowden's key
//第一遍自己写了 可以 挺成功的 点赞
//问了ai怎么优化  从 1.数据结构 2.代码冗余 3.可读性
// 我担心效率下降，因为用了unordered map ，但是解释说不会
#include <iostream>
#include <string>
#include <set>
#include <unordered_map>
#include <sstream>
using namespace std;

unordered_map<string,int> vessel()
{
    unordered_map<string,int> vessel;
    string numCommon[21] = {"0", "one", "two" ,"three" ,"four" ,"five", "six", "seven", "eight" ,"nine", "ten",
                            "eleven" ,"twelve", "thirteen", "fourteen" ,"fifteen", "sixteen",
                            "seventeen" ,"eighteen" ,"nineteen", "twenty"};
    string numOthers[8] = {"0", "a", "both","3" , "first", "second" ,"third" ,"another"};
    for (size_t i = 0; i < 21; i++)
    {
        vessel[numCommon[i]] = i;
    }
    for (size_t i = 0; i < 8; i++)
    {
        vessel[numCommon[i]] = i;
    }
    return vessel;
}



int main(){
    string sentence;
    getline(cin,sentence);
    istringstream str(sentence);
    string word;
    unordered_map<string,int> getnum = vessel();
    multiset<int> squareNum;
    while (str >> word)
    {
        if (getnum.count(word))
        {
            int x = getnum[word];
            squareNum.insert( (x*x) % 100);
        }

    }
    bool flag = 1;
    if (squareNum.empty())
    {
        cout << '0';
    }
    else 
    for (int i : squareNum)
    {
        if (flag)
        {
            cout << i ;
            flag = 0;
        }
        else
            printf("%02d" , i);
    }
    cout << endl;
}