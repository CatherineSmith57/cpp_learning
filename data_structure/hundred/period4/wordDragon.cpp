/*19. 单词接龙-BFS
单词接龙-BFS
一、问题描述
给定两个单词beginWord和endWord，以及一个字典wordList，找到从beginWord到endWord的最短转换序列的长度。

转换规则：

每次只能改变一个字母

转换过程中的中间单词必须在字典中

所有单词长度相同

二、输入形式
第一行输入beginWord。
第二行输入endWord。
第三行输入一个整数n，表示字典中单词数量。
接下来n行，每行一个单词，表示字典。

三、输出形式
输出最短转换序列的长度（包括beginWord和endWord）。如果不存在，输出0。

四、样例输入

hit
cog
6
hot
dot
dog
lot
log
cog
五、样例输出

5
六、样例说明
一个最短转换序列：hit → hot → dot → dog → cog
长度为5。

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用string、vector、queue、unordered_set。*/

#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
using namespace std;

int ladderLength(const string& beginWord, const string& endWord, unordered_set<string>& words) {
    if (!words.count(endWord)) {
        return 0;
    }

    queue<pair<string, int>> q;
    q.push({beginWord, 1});

    unordered_set<string> visited;
    visited.insert(beginWord);

    while (!q.empty()) {
        string current = q.front().first;
        int step = q.front().second;
        q.pop();

        if (current == endWord) {
            return step;
        }

        for (int i = 0; i < static_cast<int>(current.size()); ++i) {
            string next = current;

            for (char ch = 'a'; ch <= 'z'; ++ch) {
                if (next[i] == ch) {
                    continue;
                }

                next[i] = ch;

                if (words.count(next) && !visited.count(next)) {
                    visited.insert(next);
                    q.push({next, step + 1});
                }
            }
        }
    }

    return 0;
}

int main() {
    string beginWord, endWord, word;
    int n;

    cin >> beginWord;
    cin >> endWord;
    cin >> n;

    unordered_set<string> words;
    for (int i = 0; i < n; ++i) {
        cin >> word;
        words.insert(word);
    }

    cout << ladderLength(beginWord, endWord, words);
    return 0;
}
