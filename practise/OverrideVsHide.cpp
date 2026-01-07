#include <iostream>
#include <string>
using namespace std;

// ==================== 覆盖(Override) vs 隐藏(Hide) 演示 ====================
// 覆盖：重写虚函数，实现多态
// 隐藏：定义同名函数，但不是虚函数重写

// ==================== 基类定义 ====================

class Base {
public:
    // 1. 虚函数 - 可以被覆盖
    virtual void virtualFunc() {
        cout << "Base::virtualFunc() - 虚函数" << endl;
    }
    
    // 2. 普通函数 - 会被隐藏
    void normalFunc() {
        cout << "Base::normalFunc() - 普通函数" << endl;
    }
    
    // 3. 重载函数 - 会被隐藏
    void overloadedFunc() {
        cout << "Base::overloadedFunc() - 无参数版本" << endl;
    }
    
    void overloadedFunc(int param) {
        cout << "Base::overloadedFunc(int) - 有参数版本: " << param << endl;
    }
    
    // 4. 静态函数 - 会被隐藏
    static void staticFunc() {
        cout << "Base::staticFunc() - 静态函数" << endl;
    }
};

// ==================== 覆盖演示 ====================

class OverrideDemo : public Base {
public:
    // ✅ 覆盖：重写虚函数
    void virtualFunc() override {  // override关键字明确表示覆盖
        cout << "OverrideDemo::virtualFunc() - 覆盖了基类虚函数" << endl;
    }
};

// ==================== 隐藏演示 ====================

class HideDemo : public Base {
public:
    // ❌ 隐藏：不是覆盖，是隐藏
    void normalFunc() {  // 没有virtual，不是覆盖
        cout << "HideDemo::normalFunc() - 隐藏了基类普通函数" << endl;
    }
    
    // ❌ 隐藏：隐藏了基类的所有重载版本
    void overloadedFunc(string param) {  // 参数不同，但仍然隐藏
        cout << "HideDemo::overloadedFunc(string) - 隐藏了基类重载函数: " << param << endl;
    }
    
    // ❌ 隐藏：隐藏了基类静态函数
    static void staticFunc() {
        cout << "HideDemo::staticFunc() - 隐藏了基类静态函数" << endl;
    }
};

// ==================== 混合情况演示 ====================

class MixedDemo : public Base {
public:
    // ✅ 覆盖：虚函数覆盖
    void virtualFunc() override {
        cout << "MixedDemo::virtualFunc() - 覆盖虚函数" << endl;
    }
    
    // ❌ 隐藏：普通函数隐藏
    void normalFunc() {
        cout << "MixedDemo::normalFunc() - 隐藏普通函数" << endl;
    }
};

// ==================== 演示函数 ====================

void demonstrateOverride() {
    cout << "=== ✅ 覆盖(Override)演示 ===" << endl;
    
    OverrideDemo obj;
    Base* ptr = &obj;  // 向上转型
    
    cout << "直接调用: ";
    obj.virtualFunc();
    
    cout << "通过基类指针调用: ";
    ptr->virtualFunc();  // 多态：调用派生类版本
    
    cout << endl;
}

void demonstrateHide() {
    cout << "=== ❌ 隐藏(Hide)演示 ===" << endl;
    
    HideDemo obj;
    Base* ptr = &obj;  // 向上转型
    
    cout << "直接调用: ";
    obj.normalFunc();
    
    cout << "通过基类指针调用: ";
    ptr->normalFunc();  // 非多态：调用基类版本
    
    cout << "\n--- 重载函数隐藏演示 ---" << endl;
    cout << "直接调用无参数版本: ";
    // obj.overloadedFunc();  // ❌ 编译错误：被隐藏了
    
    cout << "直接调用string参数版本: ";
    obj.overloadedFunc("hello");
    
    cout << "通过基类指针调用无参数版本: ";
    ptr->overloadedFunc();  // 可以调用基类版本
    
    cout << "通过基类指针调用int参数版本: ";
    ptr->overloadedFunc(42);  // 可以调用基类版本
    
    cout << endl;
}

void demonstrateStaticHide() {
    cout << "=== 静态函数隐藏演示 ===" << endl;
    
    cout << "Base::staticFunc(): ";
    Base::staticFunc();
    
    cout << "HideDemo::staticFunc(): ";
    HideDemo::staticFunc();
    
    cout << "通过对象调用: ";
    HideDemo obj;
    obj.staticFunc();  // 调用派生类版本
    
    cout << endl;
}

void demonstrateMixed() {
    cout << "=== 混合情况演示 ===" << endl;
    
    MixedDemo obj;
    Base* ptr = &obj;
    
    cout << "虚函数(覆盖):" << endl;
    cout << "直接调用: ";
    obj.virtualFunc();
    cout << "通过基类指针: ";
    ptr->virtualFunc();  // 多态：调用派生类版本
    
    cout << "\n普通函数(隐藏):" << endl;
    cout << "直接调用: ";
    obj.normalFunc();
    cout << "通过基类指针: ";
    ptr->normalFunc();  // 非多态：调用基类版本
    
    cout << endl;
}

// ==================== 如何避免隐藏 ====================

class GoodDemo : public Base {
public:
    // ✅ 正确的覆盖
    void virtualFunc() override {
        cout << "GoodDemo::virtualFunc() - 正确覆盖" << endl;
    }
    
    // ✅ 使用using声明避免隐藏重载函数
    using Base::overloadedFunc;  // 把基类的重载函数引入派生类作用域
    
    // ✅ 添加新的重载版本
    void overloadedFunc(string param) {
        cout << "GoodDemo::overloadedFunc(string) - 新的重载版本: " << param << endl;
    }
};

void demonstrateGoodPractice() {
    cout << "=== ✅ 避免隐藏的好做法 ===" << endl;
    
    GoodDemo obj;
    
    cout << "调用基类无参数版本: ";
    obj.overloadedFunc();  // ✅ 可以调用，因为有using声明
    
    cout << "调用基类int参数版本: ";
    obj.overloadedFunc(100);  // ✅ 可以调用，因为有using声明
    
    cout << "调用派生类string参数版本: ";
    obj.overloadedFunc("test");  // ✅ 调用派生类新版本
    
    cout << endl;
}

// ==================== 考试重点总结 ====================

void showKeyPoints() {
    cout << "==================== 覆盖vs隐藏考试重点 ====================" << endl;
    
    cout << "🎯 覆盖(Override)的条件：" << endl;
    cout << "  1. 基类函数必须是virtual" << endl;
    cout << "  2. 函数名相同" << endl;
    cout << "  3. 参数列表完全相同" << endl;
    cout << "  4. const属性相同" << endl;
    cout << "  5. 返回类型兼容(协变)" << endl;
    cout << "  结果：实现多态，通过基类指针调用派生类版本" << endl;
    
    cout << "\n🚫 隐藏(Hide)的情况：" << endl;
    cout << "  1. 基类函数不是virtual(普通函数隐藏)" << endl;
    cout << "  2. 函数名相同但参数不同(重载隐藏)" << endl;
    cout << "  3. 静态函数同名(静态函数隐藏)" << endl;
    cout << "  结果：不实现多态，通过基类指针调用基类版本" << endl;
    
    cout << "\n⚠️ 隐藏的危害：" << endl;
    cout << "  1. 破坏多态性" << endl;
    cout << "  2. 隐藏基类重载函数" << endl;
    cout << "  3. 产生意外的行为" << endl;
    
    cout << "\n✅ 避免隐藏的方法：" << endl;
    cout << "  1. 使用override关键字确保覆盖" << endl;
    cout << "  2. 使用using声明引入基类重载函数" << endl;
    cout << "  3. 明确区分覆盖和隐藏的意图" << endl;
    
    cout << "\n💡 记忆口诀：" << endl;
    cout << "  虚函数重写叫覆盖，" << endl;
    cout << "  普通函数同名藏。" << endl;
    cout << "  覆盖实现多态性，" << endl;
    cout << "  隐藏破坏多态王。" << endl;
    cout << "============================================================" << endl;
}

// ==================== 主函数 ====================

int main() {
    demonstrateOverride();
    demonstrateHide();
    demonstrateStaticHide();
    demonstrateMixed();
    demonstrateGoodPractice();
    showKeyPoints();
    
    return 0;
}