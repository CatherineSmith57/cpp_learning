#include <iostream>
#include <string>
#include <queue>
using namespace std;

int main(){
    int n;
    cin >> n;
    string instru;
    queue<int> q1,q2;
    for (int i = 0; i < n; i++)
    {
        cin >> instru;
        if (instru == "PUSH")
        {
            int num;
            cin >> num;
            q1.push(num);
        }
        else if (instru == "POP")
        {
            int topnum;
            while (!q1.empty())
            {
                topnum = q1.front();
                q1.pop();
                if (q1.empty())
                {
                    break;
                }
                
                q2.push(topnum);
            }
            cout << topnum << endl;
            while (!q2.empty())
            {
                q1.push(q2.front());
                q2.pop();
            }
            
        }
        else if (instru == "TOP")
        {
            int topnum;
            while (!q1.empty())
            {
                topnum = q1.front();
                q1.pop();
                q2.push(topnum);
            }
            cout << topnum << endl;
            while (!q2.empty())
            {
                q1.push(q2.front());
                q2.pop();
            }
        }
    }
    
}

/*6
PUSH 1
PUSH 2
TOP
POP
PUSH 3
POP*/