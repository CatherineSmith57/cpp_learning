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
    Lino<T>* next;
    Lino<T>():data(""), next(nullptr){}
    Lino<T>(T v):data(v), next(nullptr){}
    Lino<T>(Lino<T>*& ln):data(ln->data),next(ln->next){}
};

template <class T>
struct DataL{
    Lino<T>* head;
    Lino<T>* tail;
    DataL<T>* nextL;
    int size;
    DataL():head(nullptr),tail(nullptr),nextL(nullptr),size(0) {}
    void addEle(T v){
        Lino<T>* new_ln = new Lino<T>(v);
        if (head == nullptr)
        {
            head = new_ln;
            tail = head;
            size++;
            return;
        }
        else{
            tail->next = new_ln;
            tail = new_ln;
            size++;
        }
        
    }
    T operator[](int i){
        Lino<T>* cn = head;
        while (cn != nullptr && i)
        {
            i--;
            cn = cn->next;
        }
        if (cn)
        {
            return cn->data;
        }
        return T(); // wawawa return default constructed T instead of NULL
    }
    void clear(){
        Lino<T>* cn = head;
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

template <class T>
struct Matrix
{
    DataL<T>* head; 
    DataL<T>* tail; 
    Matrix<T>* nextM; 
    Matrix():head(nullptr),tail(nullptr),nextM(nullptr) {}  
    void add(DataL<T>* &dtL){
        if (!head)
        {
            head = dtL;
            head->nextL = nullptr;
            tail = head;
        }
        else
        {
            tail->nextL = dtL;
            tail = dtL;
        }
    }
    void clear(){
        DataL<T>* cL = head;
        while (cL != nullptr)
        {
            DataL<T>* tL = cL;
            cL = cL->nextL;
            tL->clear();
            delete tL;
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
    Matrix<T>* Mah;
    Matrix<T>* Mat;
    table():Mah(nullptr),Mat(nullptr) {}
    void addValid(Matrix<T>* &VM){
        if (!Mah)
        {
            Mah = VM;
            Mah->nextM = nullptr;
            Mat = Mah;
        }
        else{
            Mat->nextM = VM;
            Mat = VM;
            Mat->nextM = nullptr;
        }
    }
    void show(int i){                   //change it
        
        Matrix<T>* cL = Mah;
        while (cL != nullptr && i)
        {
            i--;
            cL =  cL->nextM;        //find the i result
        }
        if (cL)
        {
            DataL<T>* cD = cL->head;     //current dataL
            while (cD != nullptr)
            {
                Lino<T>* cn = cD->head;     //current node
                while (cn != nullptr)
                {
                    fout << cn->data;
                    cn = cn->next;
                }
                fout << endl;
                cD = cD->nextL;
            }
        }
        
        
    }
};

table<string> tb;
Matrix<string> *M1 = new Matrix<string>,*M2 = new Matrix<string>;

void input1(int m,int n){
    for (int i = 0; i < m; i++)
    {
        DataL<string>* new_dtL = new DataL<string>();
        string ele;
        for (int j = 0; j < n; j++)
        {
            fin >> ele;
            new_dtL->addEle(ele);
        }
        M1->add(new_dtL);
    }
}

void input2(int m,int n){
    for (int i = 0; i < m; i++)
    {
        DataL<string>* new_dtL = new DataL<string>();
        string ele;
        for (int j = 0; j < n; j++)
        {
            fin >> ele;
            new_dtL->addEle(ele);
        }
        M2->add(new_dtL);
    }
}

template<class T>
bool Dicar(int n1,int n2, string type){
    int Ri,Sj;
    fin >> Ri >> Sj;

    DataL<string>* datL1 = M1->head;
    Matrix<string> *M3 = new Matrix<string>;

    if (Ri > n1 || Sj > n2 || Ri < 1 || Sj < 1)
    {
        return 0;                       //invalid
    }
    
    while (datL1 != nullptr)
    {
        DataL<string>* datL2 = M2->head;
        while (datL2 != nullptr)
        {
            string str1 = (*datL1)[Ri-1]; // Index from 0
            string str2 = (*datL2)[Sj-1];

            bool greater = false;
            if (type == "int") {
                if (stoi(str1) > stoi(str2)) greater = true;
            } else {
                if (str1 > str2) greater = true;
            }

            if (greater)
            {
                DataL<string>* v_L = new DataL<string>();
                string line = "";
                for (int i = 0; i < n1; i++)
                {
                    line += ((*datL1)[i] + " ");
                }
                for (int i = 0; i < n2; i++)
                {
                    line += ((*datL2)[i] + " ");
                }
                v_L->addEle(line);
                M3->add(v_L);
            }
            datL2 = datL2->nextL;
        }
        datL1 = datL1->nextL;
    }
    tb.addValid(M3);
    return 1;
}
int main(){
    int k;
    int m1,n1,m2,n2,valid_cnt = 0;
    fin >> k;
    fin.ignore();
    for (int i = 1; i <= k; i++)
    {
        string type;
        fin >> type;
        fout << "第" << i << "个" << type <<  "样例:" << endl;
        if (type == "char")
        {
            fin >> m1 >> n1;
            input1(m1,n1);
            fin >> m2 >> n2;
            input2(m2,n2);
            if (Dicar<char>(n1,n2, type))
            {
                tb.show(valid_cnt);
                valid_cnt++;
            }
            else
            {
                fout << "列号超出范围!" << endl;
            }
        }
        else if (type == "int")
        {
            fin >> m1 >> n1;
            input1(m1,n1);
            fin >> m2 >> n2;
            input2(m2,n2);
            if (Dicar<int>(n1,n2, type))
            {
                tb.show(valid_cnt);
                valid_cnt++;
            }
            else
            {
                fout << "列号超出范围!" << endl;
            }
        }
        else fout << "未知的数据类型: " << type << endl;
        fout << endl;
        M1->clear();
        M2->clear();      
        
    }
    delete M1;
    delete M2;

}

