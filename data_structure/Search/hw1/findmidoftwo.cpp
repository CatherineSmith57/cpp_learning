#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 线性合并版：把两个有序数组像归并排序一样往前走，直到走到第 n 个元素。
// 时间 O(n)，空间 O(1)。
int connect(const vector<int>& A, const vector<int>& B, int n) {
    int i = 0, j = 0;
    int cnt = 0;
    int cur = 0;
    while (i < n && j < n) {
        if (A[i] < B[j]) {
            cur = A[i];
            i++;
        } else {
            cur = B[j];
            j++;
        }
        cnt++;
        if (cnt == n) {
            return cur;
        }
    }
    while (i < n) {
        cur = A[i++];
        cnt++;
        if (cnt == n) return cur;
    }
    while (j < n) {
        cur = B[j++];
        cnt++;
        if (cnt == n) return cur;
    }
    return cur;
}

// 二分版：不直接合并，而是寻找一个切分点。
// 设 A 左边取 i 个元素，B 左边取 n-i 个元素，这样左半边一共 n 个元素。
// 如果：
//   A[i-1] <= B[n-i] 且 B[n-i-1] <= A[i]
// 那说明切分正确，左边最大值就是中位数。
int findMedian(const vector<int>& A, const vector<int>& B, int n) {
    int low = 0, high = n;
    while (low <= high) {
        int i = (low + high) / 2; // A 左边取 i 个
        int j = n - i;            // B 左边取 j 个

        int Aleft  = (i == 0 ? INT_MIN : A[i - 1]);
        int Aright = (i == n ? INT_MAX : A[i]);
        int Bleft  = (j == 0 ? INT_MIN : B[j - 1]);
        int Bright = (j == n ? INT_MAX : B[j]);

        if (Aleft <= Bright && Bleft <= Aright) {
            // 左边一共 n 个元素，所以“合并后第 n 个数”就是左边最大值
            return max(Aleft, Bleft);
        } else if (Aleft > Bright) {
            // A 左边太多了，往左收缩
            high = i - 1;
        } else {
            // A 左边太少了，往右扩张
            low = i + 1;
        }
    }
    return -1;
}

// 更推荐的写法：直接找第 k 小元素。    核心思想：每次排除 k/2 个元素
// 两个等长数组的总体中位数，就是第 n 小元素（从 1 开始数）。
int findKth(const vector<int>& A, const vector<int>& B, int k) {
    int m = (int)A.size(), n = (int)B.size();
    int i = 0, j = 0;
    while (true) {
        if (i == m) return B[j + k - 1];
        if (j == n) return A[i + k - 1];
        if (k == 1) return min(A[i], B[j]);

        int p = min(k / 2, m - i);
        int q = min(k / 2, n - j);
        int a = i + p - 1;
        int b = j + q - 1;

        if (A[a] <= B[b]) {
            i = a + 1;
            k -= p;
        } else {
            j = b + 1;
            k -= q;
        }
    }
}

int findKth_(const  vector<int>& A, const vector<int>& B, int k){
    int i = 0, j = 0;
    int sizeA = A.size(), sizeB = B.size();
    while(true){
        if(i >= sizeA){
            return B[j+k-1];
        }
        if(j >= sizeB){
            return A[i+k-1];
        }
        if(k == 1){
            return min(A[i],B[j]);
        }


        int numi = min(k/2,sizeA - i);  // 这一轮丢掉的元素数量不能大于该数组还剩下的数量
        int numj = min(k/2,sizeB - j);

        int curi = i + numi - 1;
        int curj = j + numj - 1;

        if (A[curi] < B[curj])
        {
            i += numi;
            k -= numi;
        }
        else{
            j += numj;
            k -= numj;
        }
    }
}

int main(){
    int n;
    cin >> n;
    vector<int> A(n), B(n);
    for (int i = 0;i < n;i++) cin >> A[i];
    for (int i = 0;i < n;i++) cin >> B[i];
    cout << findKth(A, B, n) << endl;
    int k;
    cin >> k;
    cout << findKth_(A, B, k) << endl;
    return 0;
}
