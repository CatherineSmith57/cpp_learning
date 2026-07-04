#include <iostream>
#include <vector>
using namespace std;
struct Node{int key;int data;Node* next;Node(int k,int d):key(k),data(d),next(nullptr){}};
struct Hash{int n;vector<Node*> hashTable;Hash(int max):n(max){hashTable.resize(n,nullptr);}void del(int key){int hashk=key%n;Node* cur=hashTable[hashk];if(cur->key==key){hashTable[hashk]=cur->next;delete cur;return;}}};
int main(){Hash ht(5); ht.del(1);}
