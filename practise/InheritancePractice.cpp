#include <iostream>
#include <string>
using namespace std;

// 基类初始化专项练习
// 重点掌握：构造函数、初始化列表、继承链

// ==================== 基础练习 ====================

// 练习1：最简单的基类初始化
class Person {
protected:
    string name;
    int age;
    
public:
    // 基类构造函数
    Person(string n, int a) : name(n), age(a) {
        cout << "Person构造函数: " << name << ", " << age << "岁" << endl;
    }
    
    void showInfo() const {
        cout << "姓名: " << name << ", 年龄: " << age << endl;
    }
};

class Student : public Person {
private:
    string studentId;
    
public:
    // TODO: 完成Student构造函数
    // 提示：需要调用Person构造函数，并初始化studentId
    Student(string n, int a, string id) : Person (n,a) , studentId(id) /* 在这里填写初始化列表 */ {
        cout << "Student构造函数: " << studentId << endl;
    }
    
    void showStudentInfo() const {
        showInfo();
        cout << "学号: " << studentId << endl;
    }
};

// ==================== 进阶练习 ====================

// 练习2：多层继承
class Vehicle {
protected:
    string brand;
    double price;
    
public:
    Vehicle(string b, double p) : brand(b), price(p) {
        cout << "Vehicle构造函数: " << brand << endl;
    }
};

class Car : public Vehicle {
protected:
    int seats;
    
public:
    // TODO: 完成Car构造函数
    // 提示：需要调用Vehicle构造函数，并初始化seats
    Car(string b, double p, int s) : Vehicle(b,p) , seats(s) /* 在这里填写初始化列表 */ {
        cout << "Car构造函数: " << seats << "座" << endl;
    }
};

class SportsCar : public Car {
private:
    double maxSpeed;
    
public:
    // TODO: 完成SportsCar构造函数
    // 提示：需要调用Car构造函数，并初始化maxSpeed
    SportsCar(string b, double p, int s, double speed) : Car(b , p , s) , maxSpeed(speed) /* 在这里填写初始化列表 */ {
        cout << "SportsCar构造函数: 最高速度" << maxSpeed << "km/h" << endl;
    }
    
    void showInfo() const {
        cout << "品牌: " << brand << ", 价格: " << price 
             << ", 座位: " << seats << ", 最高速度: " << maxSpeed << endl;
    }
};

// ==================== 特殊情况练习 ====================

// 练习3：虚继承（钻石继承问题）
class Animal {
protected:
    string species;
    
public:
    Animal(string s) : species(s) {
        cout << "Animal构造函数: " << species << endl;
    }
};

class Mammal : virtual public Animal {
protected:
    bool warmBlooded;
    
public:
    // TODO: 完成Mammal构造函数
    // 注意：虚继承时，直接调用基类构造函数
    Mammal(string s, bool warm) : Animal(s) , warmBlooded (warm) /* 在这里填写初始化列表 */ {
        cout << "Mammal构造函数" << endl;
    }
};

class Bird : virtual public Animal {
protected:
    bool canFly;
    
public:
    // TODO: 完成Bird构造函数
    Bird(string s, bool fly) : Animal (s), canFly (fly)  /* 在这里填写初始化列表 */ {
        cout << "Bird构造函数" << endl;
    }
};

class Bat : public Mammal, public Bird {
private:
    bool isNocturnal;
    
public:
    // TODO: 完成Bat构造函数
    // 注意：虚继承时，最终派生类直接调用最顶层基类构造函数
    Bat(string s, bool warm, bool fly, bool nocturnal) : Animal(s), Mammal(s,warm), Bird(s,fly) , isNocturnal(nocturnal) /* 在这里填写初始化列表 */ {
        cout << "Bat构造函数" << endl;
    }
    
    void showInfo() const {
        cout << "种类: " << species << ", 恒温: " << warmBlooded 
             << ", 会飞: " << canFly << ", 夜行: " << isNocturnal << endl;
    }
};

// ==================== 测试函数 ====================

void testBasicInheritance() {
    cout << "=== 基础继承测试 ===" << endl;
    // TODO: 创建Student对象并测试
    Student s("张三", 20, "2023001");
    s.showStudentInfo();
    cout << endl;
}

void testMultiLevelInheritance() {
    cout << "=== 多层继承测试 ===" << endl;
    // TODO: 创建SportsCar对象并测试
    SportsCar sc("法拉利", 3000000, 2, 350);
    sc.showInfo();
    cout << endl;
}

void testVirtualInheritance() {
    cout << "=== 虚继承测试 ===" << endl;
    // TODO: 创建Bat对象并测试
    Bat b("蝙蝠", true, true, true);
    b.showInfo();
    cout << endl;
}

int main() {
    testBasicInheritance();
    testMultiLevelInheritance();
    testVirtualInheritance();
    
    cout << "=== 初始化列表语法总结 ===" << endl;
    cout << "1. 派生类构造函数: 派生类名(参数) : 基类名(参数), 成员(参数) {}" << endl;
    cout << "2. 多层继承: 调用直接基类的构造函数" << endl;
    cout << "3. 虚继承: 最终派生类直接调用最顶层基类构造函数" << endl;
    
    return 0;
}

// ==================== 答案区域（完成后查看） ====================
/*
// 答案1：Student构造函数
Student(string n, int a, string id) : Person(n, a), studentId(id) {

}

// 答案2：Car构造函数
Car(string b, double p, int s) : Vehicle(b, p), seats(s) {

}

// 答案3：SportsCar构造函数
SportsCar(string b, double p, int s, double speed) : Car(b, p, s), maxSpeed(speed) {

}

// 答案4：Mammal构造函数
Mammal(string s, bool warm) : Animal(s), warmBlooded(warm) {

}

// 答案5：Bird构造函数
Bird(string s, bool fly) : Animal(s), canFly(fly) {

}

// 答案6：Bat构造函数
Bat(string s, bool warm, bool fly, bool nocturnal) 
    : Animal(s), Mammal(s, warm), Bird(s, fly), isNocturnal(nocturnal) {

}
*/