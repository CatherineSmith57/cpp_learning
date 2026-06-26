/*一、问题描述
给定一个文本字符串和一个模式字符串，使用Rabin-Karp算法查找模式在文本中的所有出现位置。

Rabin-Karp算法：使用哈希函数比较字符串，滚动哈希避免重复计算。

二、输入形式
两行输入，第一行是文本字符串，第二行是模式字符串。字符串只包含小写字母，长度不超过100000。

三、输出形式
输出所有匹配的起始位置（1-indexed），用空格分隔。如果没有匹配，输出空行。

四、样例输入

abcabcabcd
cab
五、样例输出

2 5
六、样例说明
模式"cab"在文本"abcabcabcd"中出现在位置2（abccabcabcd）和位置5（abcacabcd）。

七、评分标准
共8个测试用例。

八、类库使用要求
可以使用string，要求实现滚动哈希。*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

using ull = unsigned long long;

const ull BASE = 131;

ull getCharValue(char ch)
{
    return static_cast<ull>(ch - 'a' + 1);
}

ull buildHash(const string& s, int len)
{
    ull h = 0;
    for (int i = 0; i < len; i++)
    {
        h = h * BASE + getCharValue(s[i]);
    }
    return h;
}

bool checkEqual(const string& text, const string& pattern, int start)
{
    for (int i = 0; i < static_cast<int>(pattern.size()); i++)
    {
        if (text[start + i] != pattern[i])
        {
            return false;
        }
    }
    return true;
}

vector<int> rabinKarp(const string& text, const string& pattern)
{
    vector<int> ans;
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());

    if (m == 0 || m > n)
    {
        return ans;
    }

    ull patternHash = 0;
    ull windowHash = 0;
    ull highestPow = 1;  // BASE^(m - 1)，用于删除窗口最左字符

    for (int i = 1; i < m; i++)
    {
        highestPow *= BASE;
    }
    patternHash = buildHash(pattern, m);
    windowHash = buildHash(text, m);

    for (int i = 0; i <= n - m; i++)
    {
        if (windowHash == patternHash && checkEqual(text, pattern, i))
        {
            ans.push_back(i + 1);  // 题目要求 1-indexed
        }

        if (i < n - m)
        {
            windowHash -= getCharValue(text[i]) * highestPow;
            windowHash = windowHash * BASE + getCharValue(text[i + m]);
        }
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text, pattern;
    cin >> text >> pattern;

    vector<int> ans = rabinKarp(text, pattern);
    int len = static_cast<int>(ans.size());
    if (len == 0)
    {
        cout << "None";
        return 0;
    }
    
    for (int i = 0; i < len; i++)
    {
        if (i > 0)
        {
            cout << " ";
        }
        cout << ans[i]-1;
    }
    cout << '\n';

    return 0;
}
