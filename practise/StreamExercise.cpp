#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

// ==================== C++流类综合练习 ====================
// 涵盖：文件流、字符串流、控制符、格式化输出

// ==================== 基础练习1：控制符和格式化输出 ====================

void exercise1_Formatting() {
    cout << "=== 练习1：格式化输出和控制符 ===" << endl;
    
    // TODO1: 使用控制符格式化输出以下内容
    // 要求：
    // 1. 姓名左对齐，宽度10
    // 2. 年龄右对齐，宽度5
    // 3. 成绩固定2位小数，右对齐，宽度8
    // 4. 添加分割线
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students = {
        {"张三", 20, 95.5},
        {"李四", 19, 87.25},
        {"王五", 21, 92.125}
    };
    
    // 在这里完成格式化输出
    for (auto i : students)
    {
        cout << setw(10) <<  setiosflags(ios_base::left) << i.name
             << setw(5) << setiosflags(ios_base::right) << i.age
             << setw(8) << setiosflags(ios_base::right) << fixed << setprecision(2) <<  i.score << resetiosflags(ios_base::right)
             << endl;
        cout << setfill('-')  << setw(23) << "" << setfill(' ') << endl; //""  不输出，是占位符
    }
    
    
    
    cout << endl;
}

// ==================== 基础练习2：字符串流操作 ====================

void exercise2_StringStream() {
    cout << "=== 练习2：字符串流操作 ===" << endl;
    
    string data = "张三 20 95.5,李四 19 87.25,王五 21 92.125";
    
    // TODO2: 使用字符串流解析上面的数据
    // 要求：
    // 1. 按逗号分割每个学生信息
    // 2. 按空格分割姓名、年龄、成绩
    // 3. 存储到vector中
    // 4. 计算平均成绩
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students;
    
    // 在这里实现字符串解析
    istringstream s1(data);
    string stu2;
    //while (s1.getline(data,',')) 为什么不行这样写 cin.getline(s1,',');都可以啊
    while (getline(s1,stu2,','))// 这个是不是读取完所有数据为空时会自己判断为假？意思是s1流的内容读入stu2,以逗号为分隔，且逗号不计入吗
    {
        istringstream s2(stu2);
        Student a;
        s2 >> a.name >> a.age >> a.score; // >> 叫做‘插入符’吗 ，忽略空格？
        students.push_back(a);
    }
    double sum = 0;
    int cnt  = 0;
    for (auto i : students)
    {
        sum += i.score;
        ++cnt;
    }
    
    double aver = sum / cnt;
    cout << aver;
    cout << endl;
}

// ==================== 基础练习3：文件读写操作 ====================

void exercise3_FileOperations() {
    cout << "=== 练习3：文件读写操作 ===" << endl;
    
    // TODO3: 完成文件操作
    // 要求：
    // 1. 创建学生记录文件 "students.txt"
    // 2. 写入格式化的学生数据
    // 3. 从文件读取数据并解析
    // 4. 统计学生人数和平均成绩
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students = {
        {"张三", 20, 95.5},
        {"李四", 19, 87.25},
        {"王五", 21, 92.125}
    };
    
    // 在这里实现文件操作
    ofstream ofi("students.txt");
    for (auto i : students)
    {
        ofi << i.name << " " << i.age << " " << i.score << endl;
    }
    string s;
    ifstream inf("students.txt");
    int cnt = 0 , sum = 0;
    while (getline(inf,s))
    {
        Student a;
        istringstream s2(s);
        s2 >> a.name >> a.age >> a.score;
        cout << a.name << " " << a.age << " " << a.score << endl ;
        cnt++;
        sum += a.score;
    }
    double aver = sum / students.size();
    cout << aver;
    
    
    cout << endl;
}

// ==================== 进阶练习4：二进制文件操作 ====================

void exercise4_BinaryFile() {
    cout << "=== 练习4：二进制文件操作 ===" << endl;
    
    // TODO4: 二进制文件操作
    // 要求：
    // 1. 将学生数据以二进制格式写入文件
    // 2. 从二进制文件读取数据
    // 3. 验证数据的完整性
    
    struct Student {
        char name[20];  // 二进制文件需要固定长度 //为什么
        int age;
        double score;
    };
    
    
    
    // 在这里实现二进制文件操作
    cout << "请在这里实现二进制文件操作..." << endl;
    
    cout << endl;
}

// ==================== 进阶练习5：自定义控制符 ====================

// TODO5: 定义自定义控制符
// 要求：
// 1. 定义一个输出当前时间的控制符
// 2. 定义一个输出分割线的控制符
// 3. 定义一个颜色输出控制符（Windows下可以使用system函数）

// 在这里实现自定义控制符

void exercise5_CustomManipulators() {
    cout << "=== 练习5：自定义控制符 ===" << endl;
    
    // 在这里测试自定义控制符
    cout << "请在这里测试自定义控制符..." << endl;
    
    cout << endl;
}

// ==================== 综合练习6：学生成绩管理系统 ====================

void exercise6_StudentManagement() {
    cout << "=== 练习6：学生成绩管理系统 ===" << endl;
    
    // TODO6: 综合应用
    // 要求：
    // 1. 从文件读取学生数据
    // 2. 提供菜单：添加、删除、查询、统计、保存
    // 3. 数据持久化到文件
    // 4. 格式化输出报表
    
    struct Student {
        string id;      // 学号
        string name;    // 姓名
        int age;        // 年龄
        double score;   // 成绩
        string grade;   // 等级
    };
    
    // 在这里实现学生成绩管理系统
    cout << "请在这里实现学生成绩管理系统..." << endl;
    
    cout << endl;
}

// ==================== 答案和提示区域 ====================

void showHints() {
    cout << "==================== 答案提示 ====================" << endl;
    
    cout << "练习1提示：" << endl;
    cout << "- 使用 setw() 设置宽度" << endl;
    cout << "- 使用 left/right 设置对齐" << endl;
    cout << "- 使用 fixed << setprecision(2) 设置小数位数" << endl;
    cout << "- 使用 setfill('-') 设置填充字符" << endl;
    
    cout << "\n练习2提示：" << endl;
    cout << "- 使用 stringstream 解析字符串" << endl;
    cout << "- 使用 getline() 分割字符串" << endl;
    cout << "- 使用循环处理多个学生" << endl;
    
    cout << "\n练习3提示：" << endl;
    cout << "- 使用 ofstream 写文件" << endl;
    cout << "- 使用 ifstream 读文件" << endl;
    cout << "- 检查文件是否打开成功" << endl;
    
    cout << "\n练习4提示：" << endl;
    cout << "- 使用 ios::binary 模式" << endl;
    cout << "- 使用 write() 和 read() 函数" << endl;
    cout << "- 注意二进制数据的对齐" << endl;
    
    cout << "\n练习5提示：" << endl;
    cout << "- 定义返回 ostream& 的函数" << endl;
    cout << "- 使用 Windows API 设置颜色" << endl;
    cout << "- 获取系统时间" << endl;
    
    cout << "\n练习6提示：" << endl;
    cout << "- 使用 vector 存储学生数据" << endl;
    cout << "- 实现菜单循环" << endl;
    cout << "- 文件读写实现数据持久化" << endl;
    
    cout << "==================================================" << endl;
}

// ==================== 主函数 ====================

int main() {
    cout << "C++流类综合练习题" << endl;
    cout << "适合Windows 64位系统" << endl;
    cout << "========================================" << endl;
    
    int choice;
    do {
        cout << "\n请选择练习：" << endl;
        cout << "1. 格式化输出和控制符" << endl;
        cout << "2. 字符串流操作" << endl;
        cout << "3. 文件读写操作" << endl;
        cout << "4. 二进制文件操作" << endl;
        cout << "5. 自定义控制符" << endl;
        cout << "6. 学生成绩管理系统" << endl;
        cout << "7. 显示答案提示" << endl;
        cout << "0. 退出" << endl;
        cout << "请输入选择: ";
        
        cin >> choice;
        cin.ignore(); // 清除输入缓冲区
        
        switch (choice) {
            case 1: exercise1_Formatting(); break;
            case 2: exercise2_StringStream(); break;
            case 3: exercise3_FileOperations(); break;
            case 4: exercise4_BinaryFile(); break;
            case 5: exercise5_CustomManipulators(); break;
            case 6: exercise6_StudentManagement(); break;
            case 7: showHints(); break;
            case 0: cout << "再见！" << endl; break;
            default: cout << "无效选择，请重试！" << endl;
        }
    } while (choice != 0);
    
    return 0;
}

// ==================== 参考答案（完成后查看） ====================
/*
// 练习1参考答案：
void exercise1_Formatting() {
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students = {
        {"张三", 20, 95.5},
        {"李四", 19, 87.25},
        {"王五", 21, 92.125}
    };
    
    // 设置格式
    cout << left << setw(12) << "姓名" 
         << right << setw(6) << "年龄" 
         << setw(10) << "成绩" << endl;
    
    cout << setfill('-') << setw(28) << "" << setfill(' ') << endl;
    
    for (const auto& s : students) {
        cout << left << setw(12) << s.name
             << right << setw(6) << s.age
             << fixed << setprecision(2) << setw(10) << s.score << endl;
    }
}

// 练习2参考答案：
void exercise2_StringStream() {
    string data = "张三 20 95.5,李四 19 87.25,王五 21 92.125";
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students;
    
    stringstream ss(data);
    string studentStr;
    
    while (getline(ss, studentStr, ',')) {
        stringstream ss2(studentStr);
        Student s;
        ss2 >> s.name >> s.age >> s.score;
        students.push_back(s);
    }
    
    double total = 0;
    for (const auto& s : students) {
        cout << s.name << " " << s.age << " " << s.score << endl;
        total += s.score;
    }
    
    cout << "平均成绩: " << total / students.size() << endl;
}

// 其他练习答案类似...
*/