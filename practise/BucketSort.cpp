#include <iostream>

using namespace std;

int n[100000009],final[100000009];
int max_val;

void Sort(int a[],int total){
    for( int i=0;i < total ; ++i)
    {
        final[n[i]]++;
        if(n[i] > max_val) max_val = n[i];
    }
}
void show(int b[])
{
    for( int i=0;i <= max_val ; ++i)
    {
        if(final[i])
        {
            for(int j=0;j<final[i];j++)
            cout << i << " ";
        }
        
    }
    //cout << endl;
}
int main(){
    int num;
    cin >> num;
    for(int i=0;i<num;i++)
        cin >> n[i];
    Sort(n,num);
    show(final);
    return 0;
}