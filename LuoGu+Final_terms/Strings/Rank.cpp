//12.26
//评等级

#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Student
{
    int id,study,extra;
    int general;
    int total();
    bool isExcellent;
};

int Student::total(){
    return study + extra;
}

int main(){
    int N;
    cin >> N;
    Student p[1000];
    for (size_t i = 0; i < N; i++)
    {
        cin >> p[i].id >> p[i].study >> p[i].extra;
        if (p[i].total() > 140 && ( p[i].study * 7 + p[i].extra * 3 ) >= 800)
        {
            p[i].isExcellent = 1;
        }
        else p[i].isExcellent = 0;
        
    }
    for (size_t i = 0; i < N; i++)
    {
        if (p[i].isExcellent)
            cout << "Excellent" << endl;
        else cout << "Not excellent" << endl;
        
    }
}