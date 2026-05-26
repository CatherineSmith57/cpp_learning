#include <iostream>
using namespace std;
int main(){
    char a[50],b[50];
    int i=0;
    int j=0;
    cout << '\0';
    while((a[i]=getchar()) != '\n')
    {
        i++;
    }
    while((b[j]=getchar()) != '\n')
    {
        j++;
    }
    for (int k=0;k<i;k++)
        cout << a[k];
    for (int k=0;k<j;k++)
        cout << b[k];
    return 0;
}