//  KMP for List recursion version


#include <iostream>
#include <string>
#include <vector>
using namespace std;


template<class T>
struct Node         //single
{
    T val;
    Node<T>* next;
    Node<T>(T v):val(v),next(nullptr) {}
};

template<class T>
struct list         //without head
{
    Node<T>* head;
    Node<T>* tail;
    int cap;
    list<T>():head(nullptr),tail(nullptr),cap(0){}
    bool isEmpty(){return !cap;}
    void push(T val){
        Node<T>* n = new Node<T>(val);
        if (isEmpty())
        {
            head = n;
            tail = n;
        }
        else{
            tail->next = n;
            tail = n;
        }
        cap++;
    }
    void KMP_List();
    void KMP_List(list<T>* t);
    T& operator [](int k){
        Node<T>* cur = head;
        for (int i = 0; i < k; i++)
        {
            cur = cur->next;
        }
        return cur->val;
    }
};
int cnt;

template<class T>
bool cmp_bf(list<T>* s , list<T>* t,int is,int js){
    int i = is,j = js;
    if (i >= s->cap || j >= t->cap)
    {
        return 0;
    }
    else if (s[i] == t[j])
    {
        bool f = cmp_bf(s,t,i+1,j+1);
        if (!f)
        {
            return 0;
        }
        else return 1;
    }
    else {
        cnt++;
        return 0;
    }
}

template<class T>
T& list<T>::operator[](int k) {
    Node<T>* cur = head;
    for (int i = 0; i < k; i++)
    {
        cur = cur->next;
    }
    return cur->val;
}



int main(){
    string s,t;
    list<char>* s_ = new list<char>; 
    list<char>* t_ = new list<char>; 
    cin >> s >> t;
    int lens = s.length();
    int lent = t.length();
    for (int i = 0; i < lens; i++)
    {
        s_->push(s[i]);
    }
    for (int i = 0; i < lent; i++)
    {
        t_->push(t[i]);
    }
    t_->KMP_List();
    s_->KMP_List(t_);
    cmp_bf(s_,t_,0,0);
    cout << cnt;
}