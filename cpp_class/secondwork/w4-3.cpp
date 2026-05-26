#include <iostream>
using namespace std;

class Date{
    private:
    int day, month, year;
    public:
    Date();
    void setDate(int d, int m, int y){
        day = d;
        month = m;
        year = y;
    }
    
    void showDate(){
        cout << "Birthdate: " << year << "-" << month << "-" << day << endl;
    }
};

Date::Date(){
    day = 1;
    month = 1;
    year = 2000;
}

class People{
    public:
    int number,id;
    char sex;
    Date birthdate;
    People();
    ~People();
    People(const People &p);
    void getInfo(int num,int i,char s,Date bd);
    void showInfo();

};
People::People(){
    cout << "People object is being created." << endl;
    number = 0;
    id = 0;
    sex = ' ';
    birthdate = Date();
    
}
People::~People(){
    cout << "People object is being destroyed." << endl;
}
People::People(const People &p){
    cout << "People object is being created by copy." << endl;
    number = p.number;
    id = p.id;
    sex = p.sex;
    birthdate = p.birthdate;
}

void People::getInfo(int num,int i,char s,Date bd){
    number = num;
    id = i;
    sex =s;
    birthdate = bd;
}


void People::showInfo(){
    cout << "People's information:" << endl;
    cout << "Number:" <<number << endl;
    cout << "ID:" <<id << endl;
    cout << "Sex:" <<sex << endl;
    birthdate.showDate();
}
int main(){
    People Nove;
    Nove.number=1;
    Nove.id=123456;
    Nove.sex='m';
    Nove.birthdate.setDate(1, 1, 2000);
    Nove.getInfo( Nove.number, Nove.id, Nove.sex, Nove.birthdate);
    Nove.showInfo();
    People Veky(Nove);
    Veky.showInfo();
    return 0;
}