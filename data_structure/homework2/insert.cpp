#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

void insertv(vector<int> a,vector<int> & b){
    int n = a.size();
    if (n == 1)
        b.push_back(a[0]);
    else{

        b.insert(b.begin() + a[0] - 1,a[1]); // how to get that iterator
    }
}

void findv(vector<int> a,vector<int> & b){
    bool has_found = 0;
    for (int i = 0; i < b.size(); i++)
    {
        if (a[0] == b[i])
        {
            cout << i+1 <<"\n";
            has_found = 1;
            break;
        } 
    }
    if (!has_found)
    cout << -1 << "\n";
    
    
}

void deletev(vector<int> a,vector<int> & b){
    b.erase(b.begin() + a[0] - 1); // how to delete the a[0] num
}

int main(){
    string instrct;
    vector<int> ins_num;
    vector<int> ordered_list;
    int n;
    cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++ ) // input data
    {
        string line;
        getline(cin,line);
        istringstream lin(line);
        int j = 0;
        lin >> instrct;
        ins_num.clear();
        int num;
        while (lin >> num)
            ins_num.push_back(num);
        if (instrct == "INSERT")
            insertv(ins_num,ordered_list);
        if (instrct == "FIND")
            findv(ins_num,ordered_list);
        if (instrct == "DELETE")
            deletev(ins_num,ordered_list);            
    }
        
        
}
    
