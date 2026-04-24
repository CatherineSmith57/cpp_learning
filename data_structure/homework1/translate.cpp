#include <iostream>
#include <string>
using namespace std;

struct Node{
    int value;
    Node *next;
};

struct Cache{
    int capacity;
    Node *head;
    Node *tail;
};

bool find_w(Node *head, int num){
    while (head != NULL && head->value != num)
        head = head->next;
    if(head != NULL && head->value == num) return true;
    else 
        return false;
    
}

Node *prev_tail(Node *node , Node *tail)
{
    while (node != NULL && node->next != tail)
        node = node->next;
    return node;
}

int main(){
    int m,n;
    cin >> m >> n;
    Cache *cache = new Cache;
    cache->capacity = 0;
    cache->head = NULL;
    cache->tail = NULL;
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if(!find_w(cache->head,num))
        {
            cnt++;
            Node *newNode = new Node;
            newNode->value = num;
            newNode->next = cache->head;
            cache->head = newNode;
            if (cnt == 1)
                cache->tail = cache->head;
            cache->capacity++;
            if (cache->capacity > m)
            {
                Node *p = prev_tail(cache->head,cache->tail);
                p->next = NULL;
                Node *temp = cache->tail;
                cache->tail = p;
                delete temp;
            }
            
        }
    }
    // release memory
    while(cache->head != NULL)
    {
        Node *temp = cache->head;
        cache->head = temp->next;
        delete temp;
    }
    delete cache;
    cout << cnt;
}