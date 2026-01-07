//12.30
// less than 15 min
//just simple sorting read and write

#include <fstream>
using namespace std;
void sort(int num[],int left,int right){
    int middle = left + (right - left)/2;
    int l = left;
    int r = right;
    int midnum = num[middle];
    do
    {
        while (num[l] < midnum) l++;
        while (num[r] > midnum) r--;
        if (l <= r)
        {
            int x = num[l];
            num[l] = num[r];
            num[r]= x;
            l++;r--;
        }
        
        
        
    } while (l <= r);
    if (left < r) sort(num,left,r);
    if (l < right) sort(num,l,right);

    
    
}
int main(){
    ifstream fin("common.in");
    int n;
    fin >> n;
    // fin.ignore(); 
    int *num = new int[n]();
    for (size_t i = 0; i < n; i++)
    {
        fin >> num[i];
    //     fin.ignore(); 
    }
    sort(num,0,n-1);
    ofstream fout("common.out");
    for (size_t i = 0; i < n; i++)
    {
        fout << num[i] <<'\n';
    }
    // cout << "DONE";
    printf("DONE");
    fin.close();
    fout.close();
}