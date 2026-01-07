#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cstring>  // 添加cstring头文件用于strcmp
using namespace std;

// ==================== C++流类综合练习（最终修正版） ====================

// ==================== 基础练习1：控制符和格式化输出 ====================

void exercise1_Formatting() {
    cout << "=== 练习1：格式化输出和控制符 ===" << endl;
    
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
    
    // 修正后的格式化输出
    cout << left << setw(10) << "姓名" 
         << right << setw(5) << "年龄" 
         << setw(8) << "成绩" << endl;
    
    cout << setfill('-') << setw(23) << "" << setfill(' ') << endl;
    
    for (const auto& i : students) {
        cout << left << setw(10) << i.name
             << right << setw(5) << i.age
             << right << setw(8) << fixed << setprecision(2) << i.score
             << endl;
    }
    
    cout << endl;
}

// ==================== 基础练习2：字符串流操作 ====================

void exercise2_StringStream() {
    cout << "=== 练习2：字符串流操作 ===" << endl;
    
    string data = "张三 20 95.5,李四 19 87.25,王五 21 92.125";
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students;
    
    // 字符串流解析
    istringstream s1(data);
    string stu2;
    
    while (getline(s1, stu2, ',')) {
        istringstream s2(stu2);
        Student a;
        s2 >> a.name >> a.age >> a.score;
        students.push_back(a);
    }
    
    double sum = 0;
    for (const auto& i : students) {
        sum += i.score;
    }
    
    double aver = sum / students.size();
    cout << "平均成绩: " << fixed << setprecision(2) << aver << endl;
    cout << endl;
}

// ==================== 基础练习3：文件读写操作 ====================

void exercise3_FileOperations() {
    cout << "=== 练习3：文件读写操作 ===" << endl;
    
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
    
    // 写入文件
    ofstream ofi("students.txt");
    for (const auto& i : students) {
        ofi << i.name << " " << i.age << " " << i.score << endl;
    }
    ofi.close();
    
    // 从文件读取
    ifstream inf("students.txt");
    string s;
    int cnt = 0;
    double sum = 0;
    
    while (getline(inf, s)) {
        Student a;
        istringstream s2(s);
        s2 >> a.name >> a.age >> a.score;
        cout << a.name << " " << a.age << " " << a.score << endl;
        cnt++;
        sum += a.score;
    }
    inf.close();
    
    double aver = sum / cnt;
    cout << "平均成绩: " << fixed << setprecision(2) << aver << endl;
    
    cout << endl;
}

// ==================== 进阶练习4：二进制文件操作（详细解释版） ====================

void exercise4_BinaryFile() {
    cout << "=== 练习4：二进制文件操作（详细解释版） ===" << endl;
    
    struct Student {
        char name[20];  // 固定长度，二进制文件必需
        int age;
        double score;
    };
    
    vector<Student> students(3);  // 先创建空vector
    
    // 手动初始化每个学生
    strcpy(students[0].name, "张三");
    students[0].age = 20;
    students[0].score = 95.5;
    
    strcpy(students[1].name, "李四");
    students[1].age = 19;
    students[1].score = 87.25;
    
    strcpy(students[2].name, "王五");
    students[2].age = 21;
    students[2].score = 92.125;
    
    cout << "📝 写入二进制文件..." << endl;
    
    // 🔥 第一步：以二进制模式写入
    ofstream outFile("students.bin", ios::binary);
    if (!outFile) {
        cout << "❌ 无法创建二进制文件！" << endl;
        return;
    }
    
    // 🔥 第二步：使用 write() 函数写入
    for (const auto& s : students) {
        // reinterpret_cast<const char*>(&s) 将结构体转换为字节流
        // sizeof(Student) 确保写入正确的字节数
        outFile.write(reinterpret_cast<const char*>(&s), sizeof(Student));
        
        cout << "写入: " << s.name << " (" << sizeof(Student) << " 字节)" << endl;
    }
    outFile.close();
    cout << "✅ 二进制文件写入完成！" << endl;
    
    cout << "\n📖 读取二进制文件..." << endl;
    
    // 🔥 第三步：以二进制模式读取
    ifstream inFile("students.bin", ios::binary);
    if (!inFile) {
        cout << "❌ 无法打开二进制文件！" << endl;
        return;
    }
    
    vector<Student> readStudents;
    Student s;
    
    // 🔥 第四步：使用 read() 函数读取
    while (inFile.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        readStudents.push_back(s);
        cout << "读取: " << s.name << ", " << s.age << ", " << s.score << endl;
    }
    inFile.close();
    
    cout << "\n🔍 验证数据完整性..." << endl;
    
    // 🔥 第五步：验证数据完整性
    bool dataIntact = true;
    
    if (readStudents.size() != students.size()) {
        cout << "❌ 数据数量不匹配！写入: " << students.size() 
             << ", 读取: " << readStudents.size() << endl;
        dataIntact = false;
    }
    
    // 逐个字段验证
    for (size_t i = 0; i < min(readStudents.size(), students.size()); i++) {
        bool nameMatch = (strcmp(readStudents[i].name, students[i].name) == 0);
        bool ageMatch = (readStudents[i].age == students[i].age);
        bool scoreMatch = (abs(readStudents[i].score - students[i].score) < 0.001);
        
        cout << "学生" << (i+1) << ": ";
        cout << "姓名" << (nameMatch ? "✅" : "❌") << " ";
        cout << "年龄" << (ageMatch ? "✅" : "❌") << " ";
        cout << "成绩" << (scoreMatch ? "✅" : "❌") << endl;
        
        if (!nameMatch || !ageMatch || !scoreMatch) {
            dataIntact = false;
        }
    }
    
    if (dataIntact) {
        cout << "🎉 数据完整性验证通过！" << endl;
    } else {
        cout << "⚠️ 数据完整性验证失败！" << endl;
    }
    
    cout << "\n💡 二进制文件知识总结：" << endl;
    cout << "1. 必须使用 ios::binary 模式" << endl;
    cout << "2. 使用 write() 写入，read() 读取" << endl;
    cout << "3. 结构体成员必须是固定长度" << endl;
    cout << "4. 使用 reinterpret_cast 进行类型转换" << endl;
    cout << "5. sizeof() 确保读写正确的字节数" << endl;
    
    cout << endl;
}

// ==================== 进阶练习5：自定义控制符 ====================

// 自定义时间控制符
ostream& currentTime(ostream& os) {
    time_t now = time(0);
    char* dt = ctime(&now);
    dt[24] = '\0'; // 移除换行符
    os << "[" << dt << "] ";
    return os;
}

// 自定义分割线控制符
ostream& separator(ostream& os) {
    os << "\n" << string(50, '=') << "\n";
    return os;
}

void exercise5_CustomManipulators() {
    cout << "=== 练习5：自定义控制符 ===" << endl;
    
    // 测试自定义控制符
    cout << currentTime << "程序开始运行";
    cout << separator;
    cout << "这是自定义控制符的演示";
    cout << separator;
    cout << currentTime << "自定义控制符测试完成" << endl;
    
    cout << endl;
}

// ==================== 综合练习6：学生成绩管理系统（简化版） ====================

void exercise6_StudentManagement() {
    cout << "=== 练习6：学生成绩管理系统（简化版） ===" << endl;
    
    struct Student {
        string id;
        string name;
        int age;
        double score;
        string grade;
        
        void calculateGrade() {
            if (score >= 90) grade = "A";
            else if (score >= 80) grade = "B";
            else if (score >= 70) grade = "C";
            else if (score >= 60) grade = "D";
            else grade = "F";
        }
    };
    
    vector<Student> students;
    
    // 添加示例数据
    students.push_back({"001", "张三", 20, 95.5});
    students.push_back({"002", "李四", 19, 87.25});
    students.push_back({"003", "王五", 21, 92.125});
    
    for (auto& s : students) {
        s.calculateGrade();
    }
    
    // 显示所有学生
    cout << left << setw(8) << "学号" << setw(10) << "姓名" 
         << setw(6) << "年龄" << setw(8) << "成绩" << "等级" << endl;
    cout << string(40, '-') << endl;
    
    for (const auto& s : students) {
        cout << left << setw(8) << s.id << setw(10) << s.name
             << setw(6) << s.age << setw(8) << fixed << setprecision(1) 
             << s.score << s.grade << endl;
    }
    
    // 统计信息
    double total = 0;
    for (const auto& s : students) {
        total += s.score;
    }
    
    cout << "\n统计信息：" << endl;
    cout << "学生总数: " << students.size() << endl;
    cout << "平均成绩: " << fixed << setprecision(2) << total / students.size() << endl;
    
    cout << endl;
}

// ==================== 主函数 ====================

int main() {
    cout << "C++流类综合练习题（最终修正版）" << endl;
    cout << "适合Windows 64位系统" << endl;
    cout << "========================================" << endl;
    
    int choice;
    do {
        cout << "\n请选择练习：" << endl;
        cout << "1. 格式化输出和控制符" << endl;
        cout << "2. 字符串流操作" << endl;
        cout << "3. 文件读写操作" << endl;
        cout << "4. 二进制文件操作（详细解释）" << endl;
        cout << "5. 自定义控制符" << endl;
        cout << "6. 学生成绩管理系统（简化版）" << endl;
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
            case 0: cout << "再见！" << endl; break;
            default: cout << "无效选择，请重试！" << endl;
        }
    } while (choice != 0);
    
    return 0;
}