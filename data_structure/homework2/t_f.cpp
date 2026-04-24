// what?? just one condition makes it success?
//4.2 30min

#include <iostream>

using namespace std;

int main(){
    int n;
    char data[27];
    char out[27];
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> data[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> out[i];
    }
    for (int i = 0; i < n; i++)
    {
        if (out[i] > out[i+1])
        {
            for (int j = i+2; j < n; j++)
            {
                if (out[j] < out[i] && out[j] > out[i+1])
                {
                    cout << "false";
                    return 1;
                }
                
            }
            
        }
        
    }
    cout << "true";
    return 0;
}