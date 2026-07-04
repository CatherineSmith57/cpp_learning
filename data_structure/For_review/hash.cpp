#include <iostream>
#include <vector>
#define MAXN 9999
using namespace std;

struct Node
{
    int key;
    int data;
    Node* next;
    Node(int k,int d):key(k),data(d),next(nullptr){}
};
struct Hash
{
    int n;
    vector<Node*> hashTable;
    Hash(int max):n(max){
        hashTable.resize(n,nullptr);
    }

    ~Hash(){
        for (int i = 0; i < n; i++)
        {
            if (!hashTable[i])
            {
                continue;
            }
            else{
                Node* cur = hashTable[i];
                while (cur)
                {
                    Node* temp = cur;
                    cur = cur->next;
                    delete temp;
                    temp = nullptr;
                }
                
            }
        }
        
    }

    void insert(int key,int data){
        int hashk = key % n;
//--------- head  insert-----------
        Node* hnode = new Node(key,data);
        hnode->next = hashTable[hashk];
        hashTable[hashk] = hnode;
    
        // if (hashTable[hashk] == nullptr)
        // {
        //     Node* hnode = new Node(key,data);
        //     hashTable[hashk] = hnode;
        // }
        // else{
        //     Node* hnode = new Node(key,data);

        // }
    }
    void del(int key){
        int hashk = key % n;
        Node* cur = hashTable[hashk];
        if (!cur)
        {
            cout << "Not found\n";
            return ;
        }
        
        if (cur->key == key)
        {
            //Node* temp = cur;
            hashTable[hashk] = cur->next;
            delete cur;
            cur = nullptr;
            return;
        }
        else{
            while (cur != nullptr)
            {
                if (cur->next && cur->next->key == key)
                {
                    Node* temp = cur->next;
                    cur->next = temp->next;
                    delete temp;
                    temp = nullptr;
                    return;
                }
                cur = cur->next;
            }
            cout << "Not found\n";
        }
        
    }
    int find(int key){
        int hashk = key % n;
        Node* cur = hashTable[hashk];
        while (cur && cur->key != key)
        {
            cur = cur->next;
        }
        if (cur)
        {
            return cur->data;
        }
        else return -1;
    }

};
int main(){
    int n;
    cin >> n;
    Hash ht(n);
    ht.insert(3,30);
    ht.insert(2,20);
    ht.insert(7,70);
    cout << ht.find(3) << " ";
    ht.del(7);
    cout << ht.find(7) << " ";
    cout << ht.find(2) <<  " ";
}