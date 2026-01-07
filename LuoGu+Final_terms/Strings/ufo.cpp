//12.26
//你的飞碟在这儿 Your Ride Is Here

#include <iostream>
#include <string>
using namespace std;
int main(){
    string commet,group;
    cin >> commet >> group;
    int c = 1, g = 1;
    for (size_t i = 0; i < commet.length(); i++)
    {
        int x = commet[i] - 'A' +1;
        c *= x;
    }
    for (size_t i = 0; i < group.length(); i++)
    {
        int x = group[i] - 'A' +1;
        g *= x;
    }
    if (c % 47 == g % 47)
        cout << "GO";
    else cout << "STAY";

    
}