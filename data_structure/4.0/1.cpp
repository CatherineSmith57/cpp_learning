#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <stack>
using namespace std;
int main(){
    ifstream fin("in.txt");
    vector<char> ch;
    vector<char> output;
    char c;
    int i = 0;
    while (fin >> c)    //input
    {
        ch.push_back(c);
    }

    while (i < ch.size())    
    {
        c = ch[i];
        int j = i+1;
        while (ch[j] == c)
            ++j;            
        output.push_back(c);
        //cout << j-i << endl;
        if (j - i > 1 && j - i < 10)
            output.push_back(j-i+'0');
        else if (j - i > 9)
        {
            stack<char> s;
            int x = j - i;
            while (x > 0)
            {
                s.push(x%10 + '0');
                x /= 10;
            }
            while (!s.empty())
            {
                output.push_back(s.top());
                s.pop();
            }
            
        }
        
        i = j;
    }
    for (auto k : output)
    {
        cout << k << " ";
    }
}