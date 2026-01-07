#include <iostream>
#include <string>
using namespace std;

class Jia {
public:
    virtual void Name() = 0;
};

class Jiazheng : public Jia {
    string name;
public:
    Jiazheng() {
        Name();  // 构造函数中自动设置name
    }
    
    void Name() override {
        name = "Jiazheng";
    }
    
    string getName() const {
        return name;
    }
};

class JiaFuren : public Jia {
    string name;
public:
    JiaFuren() {
        Name();  // 构造函数中自动设置name
    }
    
    void Name() override {
        name = "JiaFuren";
    }
    
    string getName() const {
        return name;
    }
};

class JiaBaoyu : virtual public Jiazheng, virtual public JiaFuren {
    string name;
public:
    JiaBaoyu() {
        Name();  // 构造函数中自动设置name
    }
    
    void Name() override {
        name = "JiaBaoyu";
    }
    
    string getName() const {
        return name;
    }
};

class Jiawho : virtual public Jiazheng, virtual public JiaFuren {
    string name;
public:
    Jiawho() {
        Name();  // 构造函数中自动设置name
    }
    
    void Name() override {
        name = "Jiawho";
    }
    
    string getName() const {
        return name;
    }
};

int main() {
    Jiazheng Jz;
    cout << Jz.getName() << endl;
    
    JiaFuren jfr;
    cout << jfr.getName() << endl;
    
    JiaBaoyu jby;
    cout << jby.getName() << endl;
    
    Jiawho jw;
    cout << jw.getName() << endl;
    
    return 0;
}