#include <iostream>
#include <string>
using namespace std;

// ==================== 虚析构函数重要性演示 ====================
// 为什么虚析构函数是必须的？

// 情况1：没有虚析构函数的问题
class BaseWithoutVirtual {
private:
    string* data;
    
public:
    BaseWithoutVirtual() {
        data = new string("基类数据");
        cout << "BaseWithoutVirtual构造函数，分配了内存" << endl;
    }
    
    // ❌ 没有virtual关键字
    ~BaseWithoutVirtual() {
        delete data;
        cout << "BaseWithoutVirtual析构函数，释放了内存" << endl;
    }
    
    virtual void doSomething() {
        cout << "BaseWithoutVirtual::doSomething()" << endl;
    }
};

class DerivedWithoutVirtual : public BaseWithoutVirtual {
private:
    int* numbers;
    
public:
    DerivedWithoutVirtual() {
        numbers = new int[100];  // 分配大量内存
        cout << "DerivedWithoutVirtual构造函数，分配了大量内存" << endl;
    }
    
    ~DerivedWithoutVirtual() {
        delete[] numbers;
        cout << "DerivedWithoutVirtual析构函数，释放了大量内存" << endl;
    }
    
    void doSomething() override {
        cout << "DerivedWithoutVirtual::doSomething()" << endl;
    }
};

// 情况2：有虚析构函数的正确做法
class BaseWithVirtual {
private:
    string* data;
    
public:
    BaseWithVirtual() {
        data = new string("基类数据");
        cout << "BaseWithVirtual构造函数，分配了内存" << endl;
    }
    
    // ✅ 有virtual关键字
    virtual ~BaseWithVirtual() {
        delete data;
        cout << "BaseWithVirtual析构函数，释放了内存" << endl;
    }
    
    virtual void doSomething() {
        cout << "BaseWithVirtual::doSomething()" << endl;
    }
};

class DerivedWithVirtual : public BaseWithVirtual {
private:
    int* numbers;
    
public:
    DerivedWithVirtual() {
        numbers = new int[100];  // 分配大量内存
        cout << "DerivedWithVirtual构造函数，分配了大量内存" << endl;
    }
    
    ~DerivedWithVirtual() {
        delete[] numbers;
        cout << "DerivedWithVirtual析构函数，释放了大量内存" << endl;
    }
    
    void doSomething() override {
        cout << "DerivedWithVirtual::doSomething()" << endl;
    }
};

// ==================== 演示函数 ====================

void demonstrateProblem() {
    cout << "=== ❌ 没有虚析构函数的问题 ===" << endl;
    
    BaseWithoutVirtual* ptr = new DerivedWithoutVirtual();
    ptr->doSomething();
    
    cout << "\n--- 删除对象 ---" << endl;
    delete ptr;  // 🔥 危险！只调用基类析构函数
    
    cout << "\n💥 问题：DerivedWithoutVirtual的析构函数没有被调用！" << endl;
    cout << "💥 内存泄漏：numbers数组的内存没有释放！" << endl;
    cout << endl;
}

void demonstrateSolution() {
    cout << "=== ✅ 有虚析构函数的正确做法 ===" << endl;
    
    BaseWithVirtual* ptr = new DerivedWithVirtual();
    ptr->doSomething();
    
    cout << "\n--- 删除对象 ---" << endl;
    delete ptr;  // ✅ 安全！正确调用派生类析构函数
    
    cout << "\n✅ 正确：DerivedWithVirtual的析构函数被调用了！" << endl;
    cout << "✅ 内存安全：numbers数组的内存正确释放！" << endl;
    cout << endl;
}

// ==================== 原理解释 ====================

void explainPrinciple() {
    cout << "=== 🔍 虚析构函数工作原理 ===" << endl;
    
    cout << "1. 没有virtual时：" << endl;
    cout << "   delete ptr; // ptr是BaseWithoutVirtual*" << endl;
    cout << "   编译器在编译时确定：调用BaseWithoutVirtual::~BaseWithoutVirtual()" << endl;
    cout << "   结果：只调用基类析构函数" << endl;
    
    cout << "\n2. 有virtual时：" << endl;
    cout << "   delete ptr; // ptr是BaseWithVirtual*" << endl;
    cout << "   运行时多态：查找虚函数表，调用实际对象的析构函数" << endl;
    cout << "   结果：先调用DerivedWithVirtual::~DerivedWithVirtual()" << endl;
    cout << "         再调用BaseWithVirtual::~BaseWithVirtual()" << endl;
    
    cout << endl;
}

// ==================== 实际应用场景 ====================

class Animal {
protected:
    string* name;
    
public:
    Animal(string n) {
        name = new string(n);
        cout << "Animal构造函数: " << *name << endl;
    }
    
    // ✅ 虚析构函数 - 必须有！
    virtual ~Animal() {
        delete name;
        cout << "Animal析构函数: " << "释放了name" << endl;
    }
    
    virtual void makeSound() const = 0;
};

class Dog : public Animal {
private:
    string* breed;
    
public:
    Dog(string n, string b) : Animal(n) {
        breed = new string(b);
        cout << "Dog构造函数: " << *breed << endl;
    }
    
    ~Dog() {
        delete breed;
        cout << "Dog析构函数: " << "释放了breed" << endl;
    }
    
    void makeSound() const override {
        cout << *name << " (" << *breed << ") 汪汪叫" << endl;
    }
};

void demonstrateRealWorld() {
    cout << "=== 🌍 实际应用场景 ===" << endl;
    
    // 模拟动物园管理
    Animal* animals[2];
    animals[0] = new Dog("旺财", "金毛");
    animals[1] = new Dog("小黑", "拉布拉多");
    
    cout << "\n--- 动物表演 ---" << endl;
    for (int i = 0; i < 2; i++) {
        animals[i]->makeSound();
    }
    
    cout << "\n--- 动物园关门，释放所有动物 ---" << endl;
    for (int i = 0; i < 2; i++) {
        delete animals[i];  // ✅ 安全释放，因为有虚析构函数
    }
    
    cout << endl;
}

// ==================== 考试重点总结 ====================

void showKeyPoints() {
    cout << "==================== 虚析构函数考试重点 ====================" << endl;
    cout << "1. 什么时候需要虚析构函数？" << endl;
    cout << "   → 基类指针指向派生类对象时" << endl;
    cout << "   → 使用delete释放基类指针时" << endl;
    cout << "   → 派生类有需要释放的资源时" << endl;
    
    cout << "\n2. 为什么必须？" << endl;
    cout << "   → 确保派生类析构函数被调用" << endl;
    cout << "   → 防止内存泄漏" << endl;
    cout << "   → 保证资源正确释放" << endl;
    
    cout << "\n3. 语法：" << endl;
    cout << "   class Base {" << endl;
    cout << "   public:" << endl;
    cout << "       virtual ~Base() {}  // 必须有virtual" << endl;
    cout << "   };" << endl;
    
    cout << "\n4. 执行顺序：" << endl;
    cout << "   delete ptr;" << endl;
    cout << "   1. 先调用派生类析构函数" << endl;
    cout << "   2. 再调用基类析构函数" << endl;
    
    cout << "\n5. 记忆口诀：" << endl;
    cout << "   基类指针管派生，" << endl;
    cout << "   虚析构函数必须跟。" << endl;
    cout << "   没它内存会泄漏，" << endl;
    cout << "   有它资源全放净。" << endl;
    cout << "============================================================" << endl;
}

// ==================== 主函数 ====================

int main() {
    demonstrateProblem();
    demonstrateSolution();
    explainPrinciple();
    demonstrateRealWorld();
    showKeyPoints();
    
    return 0;
}