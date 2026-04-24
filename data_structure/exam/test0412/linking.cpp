#include <fstream>
#include <string>
#include <cstring>
#include <sstream>
#include <iostream>
using namespace std;

ifstream fin("in.txt");
ofstream fout("out.txt");

template <class T>
struct Lino
{

    T data;
    bool flag;
    Lino<T>* next;
    Lino<T>():data(""),flag(0), next(nullptr){}
    Lino<T>(Lino<T>*& ln):data(ln->data),flag(ln->flag),next(ln->next){}
};

template <class T>
struct List
{
    Lino<T>* head; 
    Lino<T>* tail; 
    List<T>* nextL; 
    List():head(nullptr),tail(nullptr),nextL(nullptr) {}  
    void add(Lino<T>* &lno){
        if (!head)
        {
            head = lno;
            head->next = nullptr;
            tail = head;
        }
        else
        {
            tail->next = lno;
            tail = lno;
        }
    }
    void clear(){
        Lino<T> *cn = head;
        while (cn != nullptr)
        {
            Lino<T>* tn = cn;
            cn = cn->next;
            delete tn;
        }
        head = nullptr;
        tail = nullptr;

    }
};
/*
    a b x y  data / true or false ,n1
    a b b h

*/

template <class T>
struct table
{
    List<T>* headL;
    List<T>* tailL;
    table():headL(nullptr),tailL(nullptr) {}
    void addValid(List<T>* &VL){
        if (!headL)
        {
            headL = VL;
            headL->nextL = nullptr;
            tailL = headL;
        }
        else{
            tailL->nextL = VL;
            tailL = VL;
        }
    }
    void show(int i){
        
        List<T>* cL = headL;
        while (cL != nullptr && i)
        {
            i--;
            cL =  cL->nextL;        //find the i result
        }
        if (cL)
        {
            Lino<T>* cn = cL->head;     //current node
            while (cn != nullptr)
            {
                fout << cn->data << endl;
                cn = cn->next;
            }
        }
        
        
    }
};

table<string> tb;
List<string> *L1 = new List<string>,*L2 = new List<string>;

void input1(int m,int n){   // wrong 
    int j = 0;              // make sure m rows of input
    while (j < m)
    {
        string line;
        getline(fin,line);
        //fin.ignore();           //how to use this function
        if (line != "")
        {
            Lino<string>* new_ln = new Lino<string>();
            new_ln->data = line;
            L1->add(new_ln);
            j++;            
        }
        //cout << line << endl;
    }

}

void input2(int m,int n){       // wrong  no reflash
    int j = 0;
    while (j < m)
    {
        string line;
        getline(fin,line);
        //fin.ignore();
        if (line != "")
        {
            Lino<string>* new_ln = new Lino<string>();
            new_ln->data = line;
            L2->add(new_ln);
            j++;            
        }
        //cout << line << endl;
    }
}
bool Dicar(int n1,int n2){
    int Ri,Sj;
    fin >> Ri >> Sj;
    //cout << Ri << Sj << " %" << endl;

    Lino<string>* c1 = L1->head;
    Lino<string>* c2 = L2->head;
    if (Ri > n1 || Sj > n2)
    {
        return 0;                       //invalid
    }
    
    List<string> *L3 = new List<string>;
    while (c1 != nullptr)
    {
        while (c2 != nullptr)
        {
            Lino<string>* new_n =new Lino<string>(c1);
            //cout << new_n->data << " #  " << c2->data << "   ~ ";
            new_n->data = new_n->data + " " + c2->data;
            istringstream strin(new_n->data);
            string s1,s2;
            //cout << new_n->data << "  # " << endl;
            for (int i = 1; i <= Ri; i++)
            {
                strin >> s1; 
            }
            for (int i = 1; i <= Sj; i++)
            {
                strin >> s2; 
                //cout << s2 << "^^^" << endl;
            }
            
            if (s1 > s2)
            {
                new_n->flag = 1;
                L3->add(new_n);
                //cout << s1 << " " << s2 << endl;
            }
            c2 = c2->next;
        }
        c2 = L2->head;
        c1 = c1->next;

    }
    tb.addValid(L3);
    return 1;
}
int main(){
    int k;
    int m1,n1,m2,n2;
    fin >> k;
    fin.ignore();
    //fout << "对于上述in.txt输入，输出out.txt ：" << endl;
    for (int i = 1; i <= k; i++)
    {
        string type;
        fin >> type;
        fout << "第" << i << "个" << type <<  "样例:" << endl;
        if (type == "char" || type == "int")
        {
            fin >> m1 >> n1;
            input1(m1,n1);
            fin >> m2 >> n2;
            //cout << m2 << " " << n2;
            input2(m2,n2);      // till now correct
            if (Dicar(n1,n2))
            {
                tb.show(i-1);
            }
            else
            {
                fout << "列号超出范围!" << endl;
            }
        }
        else fout << "未知的数据类型: " << type << endl;
        fout << endl;
        L1->clear();
        L2->clear();
    }
    delete L1;
    delete L2;

}

