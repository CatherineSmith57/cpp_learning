#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n,m,k;
    bool flag = 1;
    cin >> n >> k >> m;
    queue<int> carriages;
    vector<queue<int>> rails(k+1);
    vector<int> dest(n);
    queue<int> temp;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        carriages.push(x);
    }
    int expectation = 1;
    int index = 0;
    while (!carriages.empty() && flag){
        if (carriages.front() == expectation)
        {
            dest[index] = 0;
            carriages.pop();
            index++;
            expectation++;
            //continue;
        }
        else{
            // out at first step
            for (int j = 0; j < m; j++)            
                for (int i = 1; i <= k; i++)
                {
                    while(!rails[i].empty() && rails[i].front() == expectation)
                    {
                        expectation++;
                        rails[i].pop();
                    }
                }
            // in for second
            int i = 1;                  // count for rails
            bool has_put = 0;
            int x = carriages.front();
            int maxtail = -1;
            int railnum = 0;
            while (i <= k && !has_put)
            {
              
                if (!rails[i].empty())
                {
                    while (rails[i].size() > 1)
                    {
                        temp.push(rails[i].front());
                        rails[i].pop();
                    }

                    if (x > rails[i].front() && rails[i].front() > maxtail && rails[i].size() < m)
                    {
                        maxtail = rails[i].front();
                        railnum = i;
                    }
                    temp.push(rails[i].front());
                    rails[i].pop();
                    while (!temp.empty())
                    {
                        rails[i].push(temp.front());
                        temp.pop();
                    }
                    
                }
                else if (!railnum)
                {
                    rails[i].push(x);
                    dest[index] = i;
                    index++;
                    carriages.pop();
                    has_put = 1;
                }
                i++;
            }
            if (!has_put && railnum)
            {
                rails[railnum].push(x);
                dest[index] = railnum;
                index++;
                carriages.pop();
                has_put = 1;
            }
            else if(!has_put && !railnum){
                dest[index] = -1;
                index++;
                flag = 0;
                break;
            }
        }
        for (int j = 0; j < m; j++)            
            for (int i = 1; i <= k; i++)
            {
                while(!rails[i].empty() && rails[i].front() == expectation)
                {
                    expectation++;
                    rails[i].pop();
                }
            }
    }
        // OVER

    

    for (int i = 0; i < index; i++)
    {
        cout << dest[i] << " ";
    }
    cout << endl;
    // for (int i = 1; i <= k; i++)
    // {
    //     int first = 1;
    //     if(!rails[i].empty())
    //         while (!rails[i].empty())
    //         {
    //             if (first)
    //             {
    //                 cout << rails[i].front();
    //                 rails[i].pop();
    //                 first = 0;
    //             }
    //             else
    //             {
    //                 cout << "," << rails[i].front();
    //                 rails[i].pop();
    //             }
                    
    //         }
    //     else cout << "-";
    //     if (i != k)
    //     {
    //         cout << ";";        
    //     }
        
        
    // }
    // cout << endl;
    if (flag)
    {
        int first = 1;
        for (int i = 1; i <= k; i++)
        {
            
            if (first)
            {
                cout << "-";
                first = 0;
            }
            else cout << ";" << "-";
        }
        cout << endl;
        cout << "SUCCESS";
    }
    else{
        for (int i = 1; i <= k; i++)
        {
            int first = 1;
            while (!rails[i].empty())
            {
                if (first)
                {
                    cout << rails[i].front();
                    rails[i].pop();
                    first = 0;
                }
                else
                {
                    cout << "," << rails[i].front();
                    rails[i].pop();
                }
                    
            }
            if (i != k)
            {
                cout << ";";        
            }
            
            
        }
        cout << endl;
        cout << "FAIL";
    }   
}