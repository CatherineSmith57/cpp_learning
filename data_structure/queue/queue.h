// create a queue template
// border cases!!!

template <class T>
struct Node
{
    T val;
    Node<T>* next;
};

template <class T>
struct queue
{
    Node<T>* front;
    Node<T>* rear;
    int maxsize;
    int currentsize;
    queue(int n):maxsize(0),currentsize(0),maxsize(n) {}
    void push(T val);
    int getlength();
    void pop();
    void pop(int k);
};
template <class T>
void queue<T>::push(T val){
    if (currentsize == maxsize)
    {
        std::cout << "FULL" << std::endl;
        return;
    }
    
    Node<T>* new_n = new Node<T>;
    new_n->val = val;
    new_n->next = front;
    if (currentsize == 0)
    {
        front = new_n;
        rear = front;
        return;
    }
    rear->next = new_n;
    rear = new_n;
    currentsize++;
}

template <class T>
int queue<T>::getlength(){
    return currentsize;
}

template <class T>
void queue<T>::pop(){
    Node<T> temp = front;
    rear->next = front->next;
    front = front->next;
    delete temp;
    currentsize--;
}

template <class T>
void queue<T>::pop(int k){
    T x;
    for (int i = 1; i < k; i++)
    {
        x = front->val;
        pop();
        push(x);
    }
    pop();
    for (int i = 1; i < currentsize - k; i++)
    {
        x = front->val;
        pop();
        push(x);
    }
}