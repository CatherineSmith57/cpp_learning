//quick sort
// 2026.3.12 wrong again
/*
i don't know why
the wrong version: while (num[i] <= num[index]) ++i;
the middle number would be changed .
and stuck into a forever loop
// 5 1 8 3
*/

/*
Easy to go beyond! i can't imagine some strange cases
*/

#include <iostream>
using namespace std;
int num[100];
int n;

void Qsort(int left,int right){
    int index =  left + (right - left) / 2;
    int middle = num[index];
    int i = left;
    int j = right;
    while (i <= j)
    {
        while (num[i] < middle && i <= right) ++i;
        while(num[j] > middle && j >= left) --j;
        // while (num[i] <= middle && i <= right) ++i; // False
        // while(num[j] >= middle && j >= left) --j;
        if (i <= j)
        {
            int temp = num[i];
            num[i] = num[j];
            num[j] = temp;
            ++i;
            --j;
        }
    }
    for (int i = 0; i < n; i++)
        cout << num[i] <<" ";
    cout << "\n";
    if (j > left) Qsort(left,j);
    if (i < right) Qsort(i,right);
}

int main(){
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> num[i];
    }
    Qsort(0,n-1);
    for (int i = 0; i < n; i++)
        cout << num[i] <<" ";
    

}