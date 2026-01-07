//Easier but too complecated/complex! slow! stupid!

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <string>
using namespace std;
void exchange(int &a,int &b)
{
    int x;
    x = a;
    a = b;
    b = x;
}
void exchange(string &a,string &b)
{
    string c;
    c = a;
    a = b;
    b = c;
}

int main(){
    int n,k;
    cin >> n;
    int Chinese[1025],Math[1025],English[1025],Total[1025];
    
    string name[1025];
    for(int i=0; i < n; i++)
    {

        cin >> name[i] >> Chinese[i] >> Math[i] >> English[i];
        Total[i] = Chinese[i] + Math[i] + English[i];

    }

    cin >> k;
    for(int i=0; i < n; i++)
        for(int j=i+1; j < n; j++)
        {
            if(Total[j] > Total[i]) 
            {
                exchange(name[j],name[i]);
                exchange(Total[j],Total[i]);
                exchange(Chinese[j],Chinese[i]);
                exchange(Math[j],Math[i]);
                exchange(English[j],English[i]);

            }
            else if(Total[j] == Total[i])
                if  (Chinese[j] > Chinese[i])
                {
                    exchange(name[j],name[i]);
                    exchange(Total[j],Total[i]);
                    exchange(Chinese[j],Chinese[i]);
                    exchange(Math[j],Math[i]);
                    exchange(English[j],English[i]);

                }
                else if(Chinese[j] == Chinese[i])
                    if(Math[j] > Math[i])
                    {
                        exchange(name[j],name[i]);
                        exchange(Total[j],Total[i]);
                        exchange(Chinese[j],Chinese[i]);
                        exchange(Math[j],Math[i]);
                        exchange(English[j],English[i]);
                    }
                    else if(Math[j] == Math[i])
                        if(name[j] < name[i]) // ?
                        {
                            exchange(name[j],name[i]);
                            exchange(Total[j],Total[i]);
                            exchange(Chinese[j],Chinese[i]);
                            exchange(Math[j],Math[i]);
                            exchange(English[j],English[i]);
                        }
        }
    cout << name[--k] <<" " <<Total[k];
    return 0;
}