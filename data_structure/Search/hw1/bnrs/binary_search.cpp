#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;

int quick_sort(vector<int>& data_vec,int left,int right){
    if(left > right) return false;
    int i = left, j = right;
    int stdn = data_vec[left];
    while (i < j)
    {
        while (i < j && data_vec[j] > stdn) j--;
        while (i < j && data_vec[i] <= stdn) i++;
        if (i < j)
        {
            swap(data_vec[i],data_vec[j]);
            i++;
            j--;
        }

        
    }
    swap(data_vec[left],data_vec[j]);
    return j;
}

void qsor(vector<int>& data_vec,int left,int right){
    if (left < right)
    {
        int pos = quick_sort(data_vec,left,right);
        quick_sort(data_vec,left,pos-1);
        quick_sort(data_vec,pos+1,right);
    }
    
}

bool binary_search(int& target,vector<int>& data_vec,vector<int>& path){
    int len = data_vec.size();
    int left = 0,right = len-1;
    
    int i = left + (right - left)/2;
    while (i >= left && i <= right && left <= right)
    {
        if (target < data_vec[i])
        {
            path.push_back(data_vec[i]);
            right = i-1;
            i =  left + (right - left)/2;
        }
        else if (target == data_vec[i])
        {
            path.push_back(target);
            return true;
        }
        else{
            path.push_back(data_vec[i]);
            left = i+1;
            i =  left + (right - left)/2;
        }
        
    }
    return false;    
}
ofstream fout("out.txt");
void printvec(vector<int>& path){
    for (int i : path)
    {
        cout << i  << " ";
    }
    cout << "\n";
    for (int i : path)
    {
        fout << i  << " ";
    }
    fout << "\n";
}

int main(){

    ifstream fin("in.txt");
    int target;
    fin >> target;
    
    vector<int> data_vec;
    int x;
    while (fin >> x)
    {
        
        data_vec.push_back(x);
    }
    cout << "Before sorting : ";
    printvec(data_vec);
    int  right = data_vec.size()-1;
    qsor(data_vec, 0, right);
    cout << "After sorting : ";
    printvec(data_vec);
    vector<int> path;
    bool f = binary_search(target,data_vec,path);
    if (f)
        cout << "True" << "\n";
    else{
        cout << "False" <<"\n";
        return 0;
    }
    printvec(path);
    

}

// my masterpiece!