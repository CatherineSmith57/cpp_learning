#include <iostream>
#include <string>
using namespace std;

// ==================== 基类初始化速成指南 ====================

// 1. 基本语法
class Base {
protected:
    int value;
    string name;
    
public:
    Base(int v, string n) : value(v), name(n) {
        cout << "Base构造函数: value=" << value << ", name=" << name << endl;
    }
};

class Derived : public Base {
private:
    double score;
    
public:
    // 标准写法：冒号后面写基类构造函数 + 成员初始化
    Derived(int v, string n, double s) : Base(v, n), score(s) {
        cout << "Derived构造函数: score=" << score << endl;
    }
};

// 2. 多层继承
class GrandParent {
protected:
    string familyName;
    
public:
    GrandParent(string fn) : familyName(fn) {
        cout << "GrandParent: " << familyName << endl;
    }
};

class Parent : public GrandParent {
protected:
    string firstName;
    
public:
    Parent(string fn, string fn2) : GrandParent(fn), firstName(fn2) {
        cout << "Parent: " << firstName << endl;
    }
};

class Child : public Parent {
private:
    int age;
    
public:
    Child(string family, string first, int a) 
        : Parent(family, first), age(a) {  // 只调用直接父类
        cout << "Child: " << age << "岁" << endl;
    }
    
    void show() {
        cout << "完整姓名: " << familyName << firstName << ", 年龄: " << age << endl;
    }
};

// 3. 虚继承（解决钻石继承）
class Top {
protected:
    string topData;
    
public:
    Top(string data) : topData(data) {
        cout << "Top构造函数: " << topData << endl;
    }
};

class Left : virtual public Top {
protected:
    string leftData;
    
public:
    Left(string top, string left) : Top(top), leftData(left) {
        cout << "Left构造函数: " << leftData << endl;
    }
};

class Right : virtual public Top {
protected:
    string rightData;
    
public:
    Right(string top, string right) : Top(top), rightData(right) {
        cout << "Right构造函数: " << rightData << endl;
    }
};

class Bottom : public Left, public Right {
private:
    string bottomData;
    
public:
    // 虚继承时，最终派生类直接调用最顶层基类
    Bottom(string top, string left, string right, string bottom) 
        : Top(top), Left(top, left), Right(top, right), bottomData(bottom) {
        cout << "Bottom构造函数: " << bottomData << endl;
    }
    
    void show() {
        cout << "Top数据: " << topData << ", Left: " << leftData 
             << ", Right: " << rightData << ", Bottom: " << bottomData << endl;
    }
};

// ==================== 考试重点总结 ====================

void showKeyPoints() {
    cout << "==================== 考试重点 ====================" << endl;
    cout << "1. 基本语法：派生类构造函数 : 基类(参数), 成员(参数) {}" << endl;
    cout << "2. 多层继承：只调用直接父类构造函数" << endl;
    cout << "3. 虚继承：最终派生类调用最顶层基类构造函数" << endl;
    cout << "4. 初始化顺序：先基类，再成员，最后构造函数体" << endl;
    cout << "5. 必须使用初始化列表的情况：" << endl;
    cout << "   - const成员" << endl;
    cout << "   - 引用成员" << endl;
    cout << "   - 基类构造函数" << endl;
    cout << "   - 没有默认构造函数的成员对象" << endl;
    cout << "================================================" << endl;
}

// ==================== 快速测试 ====================

int main() {
    cout << "=== 基本继承测试 ===" << endl;
    Derived d(100, "测试", 95.5);
    cout << endl;
    
    cout << "=== 多层继承测试 ===" << endl;
    Child child("张", "三", 18);
    child.show();
    cout << endl;
    
    cout << "=== 虚继承测试 ===" << endl;
    Bottom bottom("顶层", "左侧", "右侧", "底部");
    bottom.show();
    cout << endl;
    
    showKeyPoints();
    
    return 0;
}

// ==================== 记忆口诀 ====================
/*
基类初始化不难记，
冒号后面写清楚。
基类构造放前面，
成员初始化跟后面。

多层继承链式调，
只找直接父类要。
虚继承时特殊点，
最终派生类来管。

const引用必须初始化，
基类构造靠列表。
顺序先基再成员，
最后执行构造体。
*/