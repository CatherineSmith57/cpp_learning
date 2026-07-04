#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#define INF 9999999
using namespace std;
struct wood
{
    int l;
    int w;
    wood(int a,int b):l(a),w(b){}
  
};
void printwoodvec(vector<wood>& arr);
int quickexchangeL(vector<wood>& arr,int left,int right){
    //wood pivot = arr[left];
    int pivotL = arr[left].l;
    int i = left;
    int j = right;
    while (i < j)
    {
        while (i < j && arr[j].l > pivotL ) j--;
        while (i < j && arr[i].l <= pivotL) i++;
        if (i < j)
        {
            swap(arr[i],arr[j]);
            // i++;
            // j--;
        }
    }
    swap(arr[j],arr[left]);
    //printwoodvec(arr);
    return j;

}

void quickSortL(vector<wood>& arr,int left,int right){
    if (left >= right) return;
    int pivotIndex = quickexchangeL(arr,left,right);
    quickSortL(arr,left,pivotIndex-1);
    quickSortL(arr,pivotIndex+1,right);    
}

int calcuTime(vector<wood>& arr){
    int len = arr.size();
    vector<bool> used(len,false);
    int time = 0;
    int wtail = INF;
    int cnt = 0;
    while (cnt < len)
    {
        bool f = 0;
        for (size_t i = 0; i < len; i++)
        {
            
            if (!used[i] && arr[i].w >= wtail )
            {
                used[i] = 1;
                wtail = arr[i].w;
                f = 1;
                cnt++;
            }
            else if(!f && !used[i]) {
                wtail = arr[i].w;
                used[i] = 1;
                time++;
                cnt++;
                f = 1;
            }            
        }
    
    }
    return time;
}

void printwoodvec(vector<wood>& arr){
    static int cnt = 0;
    cout << " >>>>>>>> "  << cnt << " :" << endl; cnt++;
    for (wood wd : arr)
    {
        cout << "(" << wd.l << "," << wd.w << ")" << endl;
    }
    
}

bool cmpStick(const wood& a, const wood& b){
    if (a.l == b.l)
    {
        return a.w < b.w;
    }
    else return a.l < b.l;
}


int main(){
    int n;
    ifstream fin("in.txt");
    //cin >> n;
    fin >> n;
    vector<wood> arr;
    for (size_t i = 0; i < n; i++)
    {
        int l,w;
        //cin >> l >> w;
        fin >> l >> w;
        wood wd(l,w);
        arr.push_back(wd);
    }

    sort(arr.begin(), arr.end(), cmpStick);

    //quickSortL(arr,0,n-1);
    //printwoodvec(arr);
    cout << calcuTime(arr);
    
}
