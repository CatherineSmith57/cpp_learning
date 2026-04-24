#include <iostream>
#include <vector>
using namespace std;
struct Node
{
    int val;
    int next;
};
int main(){
    int n;
    cin >> n;
    vector<Node> List(n+1);
    for (int i = 1; i <= n; i++)
    {
        cin >> List[i].val >> List[i].next;
    }

    int slow = 1;
    int fast = 1;
    do
    {
        if (fast != -1)        
            fast = List[fast].next;
        else {
            cout << "NO";
            return 1;
        }
        //cout << fast << " ";
        if (fast != -1)        
            fast = List[fast].next;
        else {
            cout << "NO";
            return 1;
        }
                //cout << fast << " -";

        slow = List[slow].next;
                //cout << slow << " ";

    }while (slow != fast);
    cout << "YES";
    return 0;
}