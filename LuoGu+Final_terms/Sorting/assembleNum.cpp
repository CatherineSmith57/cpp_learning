

#include <iostream>
#include <string>
using namespace std;

void sort(string num[],int left ,int right)
{
    int middle = left + (right - left)/2;
    string midnum = num[middle];
    int l = left;
    int r = right;
    do
    {
        while (num[l] > midnum) ++l;
        while (num[r] < midnum) --r;
        if (l <= r)
        {
            string x= num[l];
            num[l] = num[r];
            num[r] = x;
            l++;
            r--;
        }
        
        
    } while (l <= r);
    if (left < r) sort(num , left ,r);
    if (l < right)sort(num , l , right);

    
    
}

int main(){
    int n;
    scanf("%d" , &n);
    string num[22];
    for (int i = 0; i < n; i++)
    {
        cin >> num[i];
        
    }
    sort(num , 0 , n-1);
    for (size_t i = 0; i < n; i++)
    {
        cout << num[i];
    }
    
}
