#ifndef _HASHSET_H
#define _HASHSET_H

#include <iostream>

template <class T>
class Node
{
public:
    Node<T> *next; // to next object
    T data; // =student/teacher
    Node() : next (nullptr)  {}
};

template <class T, class HashFun, class EqualFun>
class Hashset
{
public:
    //请填写程序
    Hashset();
    ~Hashset();
    void showInfo(bool);
    void insert(T*);
    T* find(T); //Node<T>  ??? 
    void remove(T);

private:
    Node<T> **rootArr;
    //请填写程序

    int hashValue;
    const int arrCapacity = 64;
    int totalAmount;
    int rootCapacity;
    HashFun hf;
    EqualFun ef;
    
};

//请填写程序
template <class T, class HashFun, class EqualFun>
Hashset <T, HashFun, EqualFun> ::Hashset(){
    rootCapacity = arrCapacity;
    rootArr = new Node<T>* [rootCapacity]();
    totalAmount = 0;
}

template <class T, class HashFun, class EqualFun>
Hashset <T, HashFun, EqualFun> :: ~Hashset(){
    for (int i = 0; i < rootCapacity; i++)
    {
        Node<T>* cur = rootArr[i];
        while (cur != nullptr) {
            Node<T>* temp = cur;
            cur = cur->next;
            delete temp;  
        }
    }
    delete[] rootArr;
}

template <class T, class HashFun, class EqualFun>
void Hashset <T, HashFun, EqualFun> ::showInfo(bool flag){
    //show all the true/false
    for (int i = 0; i < rootCapacity; ++i) {
        cout << i  << ": ";
        Node<T>* cur = rootArr[i];
        //bool a = 0;
        while (cur != nullptr) {
            if (cur->data.sex == flag) {  // 筛选性别
                //cout << cur->data.id << endl;
                cout <<  cur->data;
                if (cur->next != nullptr)
                    cout  << " --> " ;
                    //a = 1;
            }
            cur = cur->next;
        }
        //if (a)
            cout << endl;
    }
}

template <class T, class HashFun, class EqualFun>
void Hashset <T, HashFun, EqualFun> ::insert(T* s){
    if(s == nullptr) return;
    int hashx = hf(*s) % rootCapacity;
    // 检查是否已存在
    Node<T>* cur = rootArr[hashx];
    while (cur != nullptr) {
        if (ef(cur->data, *s)) {
            delete s; 
            return;  // 已存在，不插入
        }
        cur = cur->next;
    }
    // 插入新节点（头插法）
    Node<T>* newNode = new Node<T>();
    newNode->data = *s;  // 拷贝数据
    newNode->next = rootArr[hashx];  // 新节点指向原头节点
    rootArr[hashx] = newNode;  // 更新头节点
    totalAmount++;
    delete s;  // 释放传入的临时指针

}

template <class T, class HashFun, class EqualFun>
T* Hashset <T, HashFun, EqualFun> ::find(T s ){
    int hashx = hf(s) % rootCapacity;
    Node<T>* temp = rootArr[hashx];
    while (temp != nullptr)
    {
        if ( ef(temp->data, s) )
        {
            
            return &(temp->data);
        }
            
        temp = temp->next;
    }
    //cout << s.id << "^^^" << endl;
    //cout << "The element is not here!" << endl;
    return nullptr;
}

template <class T, class HashFun, class EqualFun>
void Hashset <T, HashFun, EqualFun> ::remove(T s){
    int hashx = hf(s) % rootCapacity;
    Node<T> *cur,*prev;
    cur = rootArr[hashx];
    prev = nullptr;
    while (cur != nullptr)
    {
        if ( ef(cur->data, s) )
        {
            if(prev == nullptr)
            {
                //rootArr[hashx]->next = cur->next->next;
                rootArr[hashx] = cur->next;
            }
            else{
                prev->next = cur->next;
            } 
            totalAmount--;
            delete cur;
            break;
        }
        prev = cur;
        cur = cur->next;
    }
}

#endif
