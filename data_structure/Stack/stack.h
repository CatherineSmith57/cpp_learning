struct Node
{
    char val;
    int lev;
    Node* next;
    Node* prev;
};

struct Stack
{
    int cap;
    Node* top;
    Stack():cap(0),top(nullptr){}
    void pop();
    void push(char);
    bool isEmpty(){
        if (cap == 0)
            return 1;
        else return 0;
        
    }

};

void Stack::pop(){    
    Node* t = top;
    top = top->prev;
    delete t;
    cap--;
}

void Stack::push(char nv){
    Node* new_node = new Node;
    new_node->val = nv;
    new_node->next = nullptr;
    new_node->prev = top;
    top = new_node;
    if (nv == '+' || nv == '-')
    {
        new_node->lev = 1;
    }
    else if (nv == '*' || nv == '/')
    {
        new_node->lev = 2;
    }
    else if (nv == '(' || nv == ')')
    {
        new_node->lev = 3;
    }
    else if (nv == '#')
    {
        new_node->lev = -1;
    }
    else new_node->lev = 0;
    cap++;
}

