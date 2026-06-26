#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

// void qsort(vector<int>& box,int left,int right){
//     if (left >= right)
//     {
//         return;
//     }
//     int pivot = box[left];
//     int i = left,j = right;
//     //6 1 2 3 7 5 8 4 9
//     while (i < j)
//     {
       
//         while (i < j && box[i] <= pivot) i++;
//         while (i < j && box[j] > pivot) j--;
//         if (i < j)
//         {
//             swap(box[i],box[j]);
//         }
//         // i++;
//         // j--;
//     }
//     swap(box[left],box[i]);
//     qsort(box,left,i-1);
//     qsort(box,i+1,right);
    
    
    
// }

int sorting(vector<int>& box,int left,int right){
    int pivot = box[left];
    int i = left,j = right;
    while (i < j)
    {
        
        while (i < j && box[j] > pivot) j--;
        while (i < j && box[i] <= pivot) i++;
        //while (i < j && box[j] > pivot) j--;
        if (i < j)
        {
            swap(box[i],box[j]);
            // i++;
            // j--;
        }
        
    }
    //cout << ">>> " << i << " " << j << endl;
    swap(box[left],box[i]);
    //  for (int i : box)
    // {
    //     cout << i << " ";
    // }
    // cout << endl;
    return i;
}

void Qsort(vector<int>& box,int left,int right){
    if (left < right)
    {
        int p = sorting( box,left,right);
        Qsort(box,left,p-1);
        Qsort(box,p+1,right);
    }
}


// void qsort2(vector<int>& box,int left,int right){
//     if (left >= right)
//     {
//         return;
//     }
    
//     int mid = left + (right-left)/2;
//     int pivot = box[mid];
//     int i = left,j = right;
//     //1 2 7 6 4 5 8 9 3
//     while (i < j)
//     {
       
//         while (i < j && box[i] <= pivot) i++;
//         while (i < j && box[j] > pivot) j--;
//         if (i < j)
//         {
//             swap(box[i],box[j]);
//             // i++;
//             // j--;
//         }
//         // 
//     }
//     //swap(box[left],box[i]);
//     qsort2(box,left,j);
//     qsort2(box,j+1,right);
    
    
    
// }
int main(){
    ifstream fin("in.txt");
    
    int n,m, x;
    fin >> n >> m;
    vector<int> box(n);
    for (int i = 0; i < n; i++)
    {
        fin >> box[i];
    }
    
//    qsort(box,0,cnt-1);
    //qsort2(box,0,cnt-1);
    Qsort(box,0,n-1);
    //ofstream fout("out.txt");
    int end = n-m;
    for (int i = n-1; i >= end; i--)
    {
        
        cout << box[i] << " ";

    }
    
    
    
}