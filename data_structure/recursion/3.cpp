//  KMP for List recursion version


#include <iostream>
#include <string>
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
    void find_appear(list<T>* t,int start);
    T& operator [](int k){
        Node<T>* cur = head;
        for (int i = 0; i < k; i++)
        {
            cur = cur->next;
        }
        return cur->val;
    }
    string mk_str(int start,int len){
        Node<T>* cur = head;
        string result = "";
        while (cur && start)
        {
            start--;
            cur = cur->next;
        }
        while (cur && len)
        {
            len--;
            result += cur->val;
            cur = cur->next;
        }
        return result;
    }
};
int cnt;


template<class T>
void list<T>::find_appear(list<T>* t,int start){
    if (start + t->cap > cap) return; // Base case: not enough characters left
    
    string t_str = t->mk_str(0,t->cap);
    string s_str = mk_str(start,t->cap);
    //cout << t_str << " " << s_str << endl; 
    if (t_str == s_str)
    {
        cnt++;
    }
    this->find_appear(t,start+1);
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
    s_->find_appear(t_,0);
    cout << cnt;
}