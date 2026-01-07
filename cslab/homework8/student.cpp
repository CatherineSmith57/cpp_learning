#include <iostream>
#include <cstring>
#include <cstdlib>
#include <string>
using namespace std;

int c = 101, m = 101, t = 301;

class student
{
    public:
        int Chinese,Math,Enlish,Total;
        string name;
        student *next;
        student* find(student *p,int n);
        bool Name(student* p);
        void remove(student* p);
};

student* student::find(student *p,int n) //return "prevSmall"
{
    student *prevSmall = nullptr;
    bool f = 1;
    while(n>0)
    {
        
        if(p->Total < t || (p->Total == t && p->Chinese < c) || (p->Total == t && p->Chinese == c && p->Math < m)) 
            prevSmall = this;
        else if(Name(p)) prevSmall = this;
        else p = p->next;
    }
    if(!prevSmall)
        return prevSmall;
    return p;
}
bool student::Name(student* p){ //name that is small is in the front
    if(this->name < p->name) return 1;
    else return 0;
}
void student::remove(student* p){

}

int main(){
    int n,k;
    cin >> n;
    //
    student *root = nullptr;
    for(int i=1; i <= n; i++)
    {
        student *p = new student;
        cin >> p->name >> p->Chinese >> p->Math >> p->Enlish;
        p->Total = p->Chinese + p->Math + p->Enlish;
        p->next = root;
        root = p;
        delete p;
    }
    cin >> k; //Please find k.th student
    //Then this is a chain,ha?

    // OK test is successful
    student *newRoot = nullptr;
    //i need to sort it from small to big
    student *current = root->next;
    student *prev = root;
    student *small,*prevSmall;
    for(int i=1; i <= n; i++) //sorting
    {
        
        prevSmall = prev->find(current,n);

        small = prevSmall->next;
        small->next = newRoot;
        newRoot = small;
        remove(prevSmall);
    }
    current = newRoot;
    while( k > 1 )
    {
        current =  current->next;
        k--;
    }
    cout << current->name << " " <<(current->Chinese + current->Enlish + current->Math);
    return 0;
}