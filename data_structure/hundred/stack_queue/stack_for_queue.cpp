#include <iostream>
#include <stack>
#include <string>

using namespace std;

int main(){
    stack<int> stackIn,stackOut;
    string instru;
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> instru;
        if (instru == "ENQUEUE")
        {
            int num;
            cin >> num;
            stackIn.push(num);
        }
        else if (instru == "DEQUEUE")
        {
            if (stackIn.empty())
            {
                cout << "EMPTY" << endl;
            }            
            else{
                while (!stackIn.empty())
                {
                    stackOut.push(stackIn.top());
                    stackIn.pop();
                }
                cout << stackOut.top() << endl;
                stackOut.pop();
                while (!stackOut.empty())
                {
                    stackIn.push(stackOut.top());
                    stackOut.pop();
                }

            } 
        }
        else if (instru == "PEEK")
        {
            if (stackIn.empty())
            {
                cout << "EMPTY" << endl;
            }
            else {
                while (!stackIn.empty())
                {
                    stackOut.push(stackIn.top());
                    stackIn.pop();
                }
                cout << stackOut.top() << endl;
                while (!stackOut.empty())
                {
                    stackIn.push(stackOut.top());
                    stackOut.pop();
                }
            }
        }
    }
    
}
/*ENQUEUE 1
ENQUEUE 2
PEEK
DEQUEUE
ENQUEUE 3
DEQUE*/