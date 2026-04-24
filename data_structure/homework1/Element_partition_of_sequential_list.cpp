// A < k1 <= B < k2 <= C

#include <iostream>
using namespace std;

int num[31];   
int N;



struct Node
{
    int val;
    Node* next;
};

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
    // for (int i = 0; i < N; i++)
    //     cout << num[i] <<" ";
    // cout << "\n";
    if (j > left) Qsort(left,j);
    if (i < right) Qsort(i,right);
}

int main(){
    int k1,k2;
    cin >> k1 >> k2;
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cin >> num[i];
    }
    if (k1 > k2)
    {
        cout << "false";
        return 0;
    }
    Qsort(0,N-1);
    for (int i = 0; i < N; i++)
    {
        if (num[i] >= k1)
        {
            cout << i-1 << " ";
            break;
        }
        
    }
    for (int i = 0; i < N; i++)
    {
        if (num[i] >= k2)
        {
            cout << i;
            break;
        }
        
    }
    return 0;
}