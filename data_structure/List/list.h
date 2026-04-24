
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
        Node<T>* n = new Node<T>(v);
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
};
