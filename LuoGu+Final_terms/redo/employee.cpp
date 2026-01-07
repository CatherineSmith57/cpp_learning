// 12.31
// around 28 min
#include <iostream>
#include <iomanip>
using namespace std;

class Employee
{
private:
    int ID;
    string name;
    int salary ;

public:
    int getID(){return ID;}
    Employee(int id = 0, string name = "0", int salary = 0):ID(id) , name(name),salary(salary){}
    ~Employee(){}
    void change_name(string);
    void display();
};
void Employee::change_name(string newName){
    this->name = newName;
}
void Employee::display(){
    cout << setw(8) << name << setw(3) << ID << setw(10) << salary << endl; //defult right
}

int main()
{
    Employee p[5];
    for (size_t i = 0; i < 5; i++)
    {
        int id,salary;
        string name;
        cin >> name >> id >> salary;
        Employee p1(id , name , salary);
        p[i] = p1;
    }
    int id;
    string name;
    cin >> id >> name;
    for (size_t i = 0; i < 5; i++)
    {
        if (p[i].getID() == id)
        {
            p[i].change_name(name);
        }
        
    }
    for (size_t i = 0; i < 5; i++)
    {
        p[i].display();
    }
    
}
/*
Shalock 2001 80
Beethoven 1687 900
Brontie 605 1900
Anderson 2024 6
Catherine 2026 8888
*/

/*
Shalock 1 80
Beethov 87 900
Bront 65 1900
Anron 24 6
Carine 26 8888
*/