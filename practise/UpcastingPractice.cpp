#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ==================== 向上转型专项练习 ====================
// 向上转型：派生类对象 → 基类指针/引用
// 这是多态的基础！

// 基类
class Animal {
protected:
    string name;
    int age;
    
public:
    Animal(string n, int a) : name(n), age(a) {}
    
    // 虚函数 - 支持多态
    virtual void makeSound() const {
        cout << name << "发出动物的声音" << endl;
    }
    
    virtual void move() const {
        cout << name << "在移动" << endl;
    }
    
    // 普通函数 - 不支持多态
    void sleep() const {
        cout << name << "在睡觉" << endl;
    }
    
    // getter函数
    string getName() const { return name; }
    int getAge() const { return age; }
    
    // 虚析构函数 - 必须有！
    virtual ~Animal() {
        cout << name << "Animal析构函数" << endl;
    }
};

// 派生类1
class Dog : public Animal {
private:
    string breed;
    
public:
    Dog(string n, int a, string b) : Animal(n, a), breed(b) {}
    
    // 重写虚函数
    void makeSound() const override {
        cout << name << "汪汪叫" << endl;
    }
    
    void move() const override {
        cout << name << "在奔跑" << endl;
    }
    
    // Dog特有的函数
    void wagTail() const {
        cout << name << "摇尾巴" << endl;
    }
    
    ~Dog() {
        cout << name << "Dog析构函数" << endl;
    }
};

// 派生类2
class Cat : public Animal {
private:
    bool isIndoor;
    
public:
    Cat(string n, int a, bool indoor) : Animal(n, a), isIndoor(indoor) {}
    
    // 重写虚函数
    void makeSound() const override {
        cout << name << "喵喵叫" << endl;
    }
    
    void move() const override {
        cout << name << "在悄悄行走" << endl;
    }
    
    // Cat特有的函数
    void climb() const {
        cout << name << "在爬树" << endl;
    }
    
    ~Cat() {
        cout << name << "Cat析构函数" << endl;
    }
};

// ==================== 向上转型演示 ====================

void demonstrateBasicUpcasting() {
    cout << "=== 基本向上转型演示 ===" << endl;
    
    // 创建派生类对象
    Dog dog("旺财", 3, "金毛");
    Cat cat("咪咪", 2, true);
    
    // 向上转型：派生类对象 → 基类指针
    Animal* animalPtr1 = &dog;  // Dog* → Animal*
    Animal* animalPtr2 = &cat;  // Cat* → Animal*
    
    cout << "\n--- 通过基类指针调用 ---" << endl;
    animalPtr1->makeSound();  // 多态：调用Dog的makeSound
    animalPtr2->makeSound();  // 多态：调用Cat的makeSound
    
    animalPtr1->move();        // 多态：调用Dog的move
    animalPtr2->move();        // 多态：调用Cat的move
    
    animalPtr1->sleep();       // 非多态：调用Animal的sleep
    animalPtr2->sleep();       // 非多态：调用Animal的sleep
    
    cout << "\n--- 注意：不能通过基类指针调用派生类特有函数 ---" << endl;
    // animalPtr1->wagTail();  // ❌ 错误：Animal类没有wagTail函数
    // animalPtr2->climb();    // ❌ 错误：Animal类没有climb函数
    
    cout << endl;
}

// ==================== 向上转型在函数中的应用 ====================

void processAnimal(Animal* animal) {
    cout << "处理动物: " << animal->getName() << endl;
    animal->makeSound();  // 多态调用
    animal->move();       // 多态调用
}

void demonstrateFunctionParameter() {
    cout << "=== 函数参数中的向上转型 ===" << endl;
    
    Dog dog("小黄", 4, "拉布拉多");
    Cat cat("小花", 1, false);
    
    // 派生类对象可以传递给基类指针参数
    processAnimal(&dog);  // Dog* → Animal*
    processAnimal(&cat);  // Cat* → Animal*
    
    cout << endl;
}

// ==================== 向上转型在容器中的应用 ====================

void demonstrateContainer() {
    cout << "=== 容器中的向上转型 ===" << endl;
    
    // 创建不同类型的动物
    Dog dog1("大黄", 5, "德牧");
    Dog dog2("小白", 2, "比熊");
    Cat cat1("黑猫", 3, true);
    Cat cat2("橘猫", 4, false);
    
    // 用基类指针容器存储所有动物
    vector<Animal*> animals;
    
    // 向上转型：所有派生类指针都可以存入基类指针容器
    animals.push_back(&dog1);  // Dog* → Animal*
    animals.push_back(&cat1);  // Cat* → Animal*
    animals.push_back(&dog2);  // Dog* → Animal*
    animals.push_back(&cat2);  // Cat* → Animal*
    
    cout << "\n--- 统一处理所有动物 ---" << endl;
    for (size_t i = 0; i < animals.size(); i++) {
        cout << "动物 " << (i+1) << ": ";
        animals[i]->makeSound();  // 多态调用
    }
    
    cout << endl;
}

// ==================== 动态内存分配与向上转型 ====================

void demonstrateDynamicAllocation() {
    cout << "=== 动态内存分配与向上转型 ===" << endl;
    
    // 动态创建派生类对象，用基类指针管理
    Animal* animals[4];
    
    animals[0] = new Dog("动态狗1", 1, "哈士奇");
    animals[1] = new Cat("动态猫1", 2, true);
    animals[2] = new Dog("动态狗2", 3, "柯基");
    animals[3] = new Cat("动态猫2", 4, false);
    
    cout << "\n--- 处理动态分配的动物 ---" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "动物 " << (i+1) << ": ";
        animals[i]->makeSound();
    }
    
    cout << "\n--- 释放内存 ---" << endl;
    for (int i = 0; i < 4; i++) {
        delete animals[i];  // 虚析构函数确保正确调用派生类析构函数
    }
    
    cout << endl;
}

// ==================== 向上转型的限制 ====================

void demonstrateLimitations() {
    cout << "=== 向上转型的限制 ===" << endl;
    
    Dog dog("限制测试狗", 3, "泰迪");
    Animal* animalPtr = &dog;  // 向上转型
    
    cout << "✅ 可以访问基类成员:" << endl;
    cout << "名称: " << animalPtr->getName() << endl;
    cout << "年龄: " << animalPtr->getAge() << endl;
    
    cout << "\n✅ 可以调用虚函数(多态):" << endl;
    animalPtr->makeSound();  // 调用Dog的版本
    
    cout << "\n❌ 不能访问派生类特有成员:" << endl;
    // animalPtr->wagTail();  // 编译错误：Animal类没有wagTail函数
    
    cout << "\n--- 如果需要调用派生类特有函数，需要向下转型 ---" << endl;
    Dog* dogPtr = dynamic_cast<Dog*>(animalPtr);  // 向下转型
    if (dogPtr != nullptr) {
        dogPtr->wagTail();  // 现在可以调用了
    }
    
    cout << endl;
}

// ==================== 考试重点总结 ====================

void showKeyPoints() {
    cout << "==================== 向上转型考试重点 ====================" << endl;
    cout << "1. 定义：派生类对象/指针 → 基类指针/引用" << endl;
    cout << "2. 语法：Animal* ptr = &dog;  // 自动转换" << endl;
    cout << "3. 多态：通过基类指针调用虚函数，实际执行派生类版本" << endl;
    cout << "4. 限制：只能访问基类定义的成员，不能访问派生类特有成员" << endl;
    cout << "5. 应用场景：" << endl;
    cout << "   - 函数参数统一处理" << endl;
    cout << "   - 容器存储不同派生类对象" << endl;
    cout << "   - 实现多态数组" << endl;
    cout << "6. 注意事项：" << endl;
    cout << "   - 基类必须有虚析构函数" << endl;
    cout << "   - 虚函数才能实现多态" << endl;
    cout << "   - 向上转型是安全的，自动进行" << endl;
    cout << "============================================================" << endl;
}

// ==================== 主函数 ====================

int main() {
    demonstrateBasicUpcasting();
    demonstrateFunctionParameter();
    demonstrateContainer();
    demonstrateDynamicAllocation();
    demonstrateLimitations();
    showKeyPoints();
    
    return 0;
}

// ==================== 记忆口诀 ====================
/*
向上转型很简单，
派生基类指针连。
虚函数调用多态现，
特有成员看不见。

函数参数用基类，
统一处理很方便。
容器存储基类针，
不同对象一起管。

虚析构函数必须有，
内存释放不遗漏。
向上转型自动转，
安全可靠不用愁。
*/