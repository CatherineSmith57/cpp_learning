#include <iostream>
#include <string>
#define MAXSIZE 100000
using namespace std;
int stack[MAXSIZE];
int main(){
    int n,m ;
    cin >> n >> m;
    int index = -1;
    for (int i = 0; i < m; i++)
    {
        string instru;
        cin >> instru;
        if (instru == "PUSH")
        {
            int num;
            cin >> num;
            if (index+1 >= n)
            {
                cout << "FULL" << endl;
            }
            else{
                index++;
                stack[index] = num;
                
            }
            
        }
        else if (instru == "POP")
        {
            if (index == -1)
            {
                cout << "EMPTY" << endl;
            }
            else {
                cout << stack[index] << endl;
                index--;
            }
        }
        else if (instru == "TOP")
        {
            if (index == -1)
            {
                cout << "EMPTY" << endl;
            }
            else 
                cout << stack[index] << endl;
        }
        else if (instru == "SIZE")
        {
            cout << index+1 << endl;
        }
        
        
    }
    
}