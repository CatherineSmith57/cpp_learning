//12.27
//find the kth num
// use set : TLE

// 12.28 递归条件错误
//      if(left < r) qsort(num,left,r);
//     if(l < right) qsort(num,l,right);
// 这里区间是动态的，不能用middle，不然死在里面
//总之这是一个大点，其他没什么问题
//但是这题要用 QuickSelect ，要再学一下 ，分治算法
    
/*
#include <iostream>
#include <set>
using namespace std;
int main(){
    int n ,k;
    cin >> n >> k;
    multiset<int> nums;
    for (size_t i = 0; i < n; i++)
    {
        int x;
        scanf("%d", &x);
        nums.insert(x);
    }
    for (auto i : nums)
    {
        if (k == 0)
        {
            cout << i;
            break;
        }
        
        else --k;        
    }
    
}
*/

#include <iostream>
using namespace std;

void qsort(int* & num , int left ,int right)
{
    int middle = left + ( right - left) / 2 ;
    int midNum = num[middle];
    //cout << midNum << "   @^^^^^^^\n";
    int l = left;
    int r = right;
    do
    {
        while (num[l] < midNum) l++;
        while (num[r] > midNum) r--;
        //printf("%d %d \n",l ,r);
        if (l <= r)
        {
            int x = num[l];
            num[l] = num[r];
            num[r] = x;
            r--;
            l++;
        }

    } while (l <= r);
    if(left < r) qsort(num,left,r);
    if(l < right) qsort(num,l,right);
    return;

}

int main(){
    int n ,k;
    cin >> n >> k;
    int *num = new int[n](); // why can allocate so much space to a pointer?
    
    for (int i = 0; i < n; i++)
    {
        int x ;
        cin >> x;
        num[i] = x;
    }
    qsort(num , 0 , n-1);
    cout << num[k];
    cout << '\n';
    // for (size_t i = 0; i <= n-1; i++)
    //         {
    //             printf("  %d ",num[i]);
    //         }
    //        cout << '\n';

    delete[] num;
    
    return 0;
}
