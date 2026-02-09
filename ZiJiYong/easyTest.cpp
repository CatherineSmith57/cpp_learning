#include <iostream>
#include<string>
using namespace std;
int main(){
//     unsigned int x = 3;
//     typedef unsigned char* pointer;
//     pointer start;
//     int a = 12345;
//     start = (pointer) &a;

//     size_t len = sizeof(a);
//     for (size_t i = 0; i < len; i++)
//     {
//         printf("%p\t%d\n",start +i ,start[i]);
//         printf("\n");
//     }
    
    // for (unsigned int i = x-1; i < x; i--)
    // {
    //     cout << "ERROR" << endl;
    // }
    
    //cout << x + y;

    //cout << sizeof(int*);
    string str;
    while (getline(cin,str))
    {
        //if(str == "") break;
        if (str.empty()) {
            break;
        }
        else cout << "continue" << endl;
    }
    /*
    abc 1 new
    wer 2 old
    */
}

