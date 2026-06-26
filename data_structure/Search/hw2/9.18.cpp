#include <iostream>
#include <queue>
#include <stack>
#include <sstream>
#include <string>
using namespace std;

template<class T>
struct Hnode
{
    int key;
    T value;
    Hnode<T>* next;
    Hnode(int k,T v):key(k),value(v),next(nullptr){}

};
template<class T>
class HashTable2
{
    private:
        int elenum;
        int len;
        Hnode<T>** hash;
    public:
    HashTable2(){}
    HashTable2(int m):len(m){       // hash constructor
        elenum = 0;
        hash = new Hnode<T>*[len];
        for (int i = 0; i < len; i++)
        {
            hash[i] = nullptr;
        }
    }
    ~HashTable2(){
        for (int i = 0; i < len; i++)
        {
            Hnode<T>* cur = hash[i];
            while (cur)
            {
                Hnode<T>* temp = cur->next;
                delete cur;
                cur = temp;
            }
            
        }
        delete [] hash;     // 只能删new出来的
    }
    void insert(int k,T v){
        int d = k % len;
        Hnode<T>* p = new Hnode<T>(k,v);
        p->next = hash[d];
        hash[d] = p;
        elenum++;
    }
    int ASL1(vector<int>& arr){
        int sum = 0;
        for (int i : arr)
        {
            int cnt = 1;
            int k = i;
            int d = k % len;
            Hnode<T>* cur = hash[d];
            while (cur && cur->key != k)
            {
                cur = cur->next;
                cnt++;
            }
            sum += cnt;
        }
        int n = arr.size();
        return sum / n;
    }
    int ASL1(){
        int sum = 0;
        for (int i = 0; i < elenum;i++)
        {
            int cnt = 0;
            Hnode<T>* cur = hash[i];            
            while (cur)
            {
                cur = cur->next;
                cnt++;
            }
            sum += cnt;
        }
        
        return sum / elenum;
    }
};


int main(){
    int n;
    cin >> n;
    HashTable2<int> hash(n); 
    vector<int> arr;
    for (int i = 0; i < n; i++)
    {
        string instr;
        int k,v;
        cin >> k >> v;
        hash.insert(k,v);
        arr.push_back(k);
    }
    cout << hash.ASL1();
    
}
    

