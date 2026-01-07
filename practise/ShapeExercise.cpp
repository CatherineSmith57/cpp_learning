#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// 任务：完成以下图形类的设计
// 要求：
// 1. Shape是抽象基类，包含纯虚函数getArea()和getPerimeter()
// 2. Rectangle和Circle继承自Shape
// 3. Square继承自Rectangle
// 4. 所有派生类都要重写getArea()和getPerimeter()函数
// 5. 添加适当的构造函数和const成员函数
// 6. 在main函数中测试多态性

class Shape {
public:
    // 纯虚函数：获取面积
    virtual double getArea() const = 0;
    
    // 纯虚函数：获取周长
    virtual double getPerimeter() const = 0;
    
    // 虚函数：获取形状名称（提供默认实现）
    virtual string getName() const {
        return "Shape";
    }
    
    // 虚析构函数
    virtual ~Shape() {}
};

class Rectangle : public Shape {
protected:
    double width;
    double height;
    
public:
    // 构造函数
    Rectangle(double w, double h);
    
    // 重写纯虚函数
    double getArea() const override;
    double getPerimeter() const override;
    
    // 重写getName函数
    string getName() const override;
    
    // 添加getter函数
    double getWidth() const;
    double getHeight() const;
};

class Circle : public Shape {
private:
    double radius;
    
public:
    // 构造函数
    Circle(double r);
    
    // 重写纯虚函数
    double getArea() const override;
    double getPerimeter() const override;
    
    // 重写getName函数
    string getName() const override;
    
    // 添加getter函数
    double getRadius() const;
};

class Square : public Rectangle {
public:
    // 构造函数
    Square(double side);
    
    // 重写getName函数
    string getName() const override;
    
    // 添加getter函数
    double getSide() const;
};

int main() {
    // 测试代码
    Shape* shapes[4];
    
    // 创建不同形状的对象
    shapes[0] = new Rectangle(5.0, 3.0);
    shapes[1] = new Circle(2.5);
    shapes[2] = new Square(4.0);
    shapes[3] = new Rectangle(6.0, 2.0);
    
    // 使用多态性输出各种形状的信息
    cout << "形状信息：" << endl;
    cout << "------------------------" << endl;
    
    for (int i = 0; i < 4; i++) {
        cout << "形状 " << i+1 << ": " << shapes[i]->getName() << endl;
        cout << "面积: " << shapes[i]->getArea() << endl;
        cout << "周长: " << shapes[i]->getPerimeter() << endl;
        cout << "------------------------" << endl;
    }
    
    // 测试具体的类功能
    Rectangle rect(5.0, 3.0);
    Circle circle(2.5);
    Square square(4.0);
    
    cout << "具体测试：" << endl;
    cout << "矩形 - 宽: " << rect.getWidth() << ", 高: " << rect.getHeight() << endl;
    cout << "圆形 - 半径: " << circle.getRadius() << endl;
    cout << "正方形 - 边长: " << square.getSide() << endl;
    
    // 释放内存
    for (int i = 0; i < 4; i++) {
        delete shapes[i];
    }
    
    return 0;
}

// 请在这里实现所有的成员函数

// Rectangle类的实现
Rectangle::Rectangle(double w, double h) : width(w) , height (h) {
    // TODO: 初始化width和height
}

double Rectangle::getArea() const {
    // TODO: 计算矩形面积

    return width*height;  // 请修改这里
}

double Rectangle::getPerimeter() const {
    // TODO: 计算矩形周长
    return 2*(height + width);  // 请修改这里
}

string Rectangle::getName() const {
    // TODO: 返回形状名称
    return "Rectangle";   // 请修改这里
}

double Rectangle::getWidth() const {
    // TODO: 返回宽度
    return width;  // 请修改这里
}

double Rectangle::getHeight() const {
    // TODO: 返回高度
    return height;  // 请修改这里
}

// Circle类的实现
Circle::Circle(double r) : radius (r) {
    // TODO: 初始化radius
}

double Circle::getArea() const {
    // TODO: 计算圆形面积 (π * r²)
    return 3.14 * radius * radius;  // 请修改这里
}

double Circle::getPerimeter() const {
    // TODO: 计算圆形周长 (2 * π * r)
    return 3.14 * radius * 2;  // 请修改这里
}

string Circle::getName() const {
    // TODO: 返回形状名称
    return "Circle";   // 请修改这里
}

double Circle::getRadius() const {
    // TODO: 返回半径
    return radius;  // 请修改这里
}

// Square类的实现
Square::Square(double side) : Rectangle(side, side) {
    // TODO: 使用Rectangle的构造函数初始化正方形
}

string Square::getName() const {
    // TODO: 返回形状名称
    return "Square";   // 请修改这里
}

double Square::getSide() const {
    // TODO: 返回边长（正方形的宽和高相等）
    return height;  // 请修改这里
}