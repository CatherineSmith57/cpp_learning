#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;

bool quick_sort(vector<int>& data_vec,int left,int right){
    if(left > right) return false;
    int i = left, j = right;
    int stdn = data[]
    while (left < right)
    {
        /* code */
    }
    
}

int main(){

    ifstream fin("in.txt");
    int target;
    getline(fin,target);
    string data;
    cin.ignore();
    getline(fin,data);
    istringstream in(data);
    vector<int> data_vec;
    while (in)
    {
        int x;
        in >> x;
        data_vec.push_back(x);
    }
    
    int left = 0, right = data.size()-1;
    bool f = quick_sort(data_vec, left, right);
    if (f)
        cout << "True";
    else
        cout << "False";
}