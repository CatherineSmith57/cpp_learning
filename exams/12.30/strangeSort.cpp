//shit shit shit  12.30



#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct strangeSort
{
    string str;
    int rank;
};

void sort(strangeSort  obj[],int left,int right)
{
    int l =left;
    int r = right;
    int middle = left + (right - left)/2;
    string midstr = obj[middle].str;
    do
    {
        while (obj[l].str [0] < midstr[0]) l++;
        while (obj[r].str [0] > midstr[0]) r--;
        if (l <= r)
        {
            if (obj[l].str [0] == obj[r].str [0] )
            {//&& obj[l].rank > obj[r].rank
                cout << obj[l].rank << ' ' << obj[r].rank <<endl;
                string x = obj[l].str;
                obj[l].str = obj[r].str;
                obj[r].str = x;
                l++;
                r--;
            }
            else{
                string x = obj[l].str;
                obj[l].str = obj[r].str;
                obj[r].str = x;
                l++;
                r--;
            }
        }
        
        
    } while (l <= r);
    if (left < r) sort(obj,left,r);
    if (l < right) sort(obj,l,right);
    
}

int main(){
    ifstream fin("filezip.in");
    ofstream fout("filezip.out");
    string l1,l2;
    getline(fin,l1);
    getline(fin,l2);
    int n = l1[0] - '0';
    strangeSort *obj = new strangeSort[n]();
    for (size_t i = 0; i < n; i++)
    {
        obj[i].str = l2.substr(i,n-i)+ l2.substr(0,i);
        obj[i].rank = i;
    }
    
    
    sort(obj,0,n-1);
    for (size_t i = 0; i < n; i++)
    {
        cout << obj[i].str<<endl;
    }
    string str2;
    for (size_t i = 0; i < n; i++)
    {
        str2 += obj[i].str[n-1];
    }
    int k;
    for (size_t i = 0; i < n; i++)
    {
        if (l2[0] == str2[i] && obj[i].rank == 0)
        {
            k = i;
            break;
        }
        
    }
    
    fout << str2 <<endl;
    fout << k;
}