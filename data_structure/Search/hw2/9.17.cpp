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
    void remove(int k){
        int d = k % len;
        Hnode<T>* cur = hash[d];
        Hnode<T>* pren = nullptr;
        bool found = 0;
        while (cur)
        {
            if (cur->key == k)
            {
                Hnode<T>* temp = cur->next;
                delete cur;
                cur = temp;
                if (pren)
                {
                    pren->next = cur;
                }   
                else hash[d] = cur;            
                cout << "Delete successfully" << endl;
                found = 1;
                elenum--;
                continue;
            }
            pren = cur;
            cur = cur->next;
        }
        if (!found)
        {
            cout << "Key not found" << endl;
        }
        
        
    }
};


int main(){
    int n;
    cin >> n;
    HashTable2<int> hash(n); 
    for (int i = 0; i < n; i++)
    {
        string instr;
        int k,v;
        cin >> instr;
        if (instr == "insert")
        {
            cin >> k >> v;
            hash.insert(k,v);
        }
        else if (instr == "remove")
        {
            cin >> k;
            hash.remove(k);
        }
        
    }
    
}

/*6
insert 5 10
insert 15 20
remove 5
remove 10
insert 25 30
remove 25*/