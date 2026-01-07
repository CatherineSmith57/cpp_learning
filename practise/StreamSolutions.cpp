#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <ctime>
#include <windows.h>
using namespace std;

// ==================== 流类练习参考答案 ====================

// ==================== 练习1：格式化输出答案 ====================

void solution1_Formatting() {
    cout << "=== 练习1答案：格式化输出和控制符 ===" << endl;
    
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
    
    // 格式化输出
    cout << left << setw(12) << "姓名" 
         << right << setw(6) << "年龄" 
         << setw(10) << "成绩" << endl;
    
    cout << setfill('-') << setw(28) << "" << setfill(' ') << endl;
    
    for (const auto& s : students) {
        cout << left << setw(12) << s.name
             << right << setw(6) << s.age
             << fixed << setprecision(2) << setw(10) << s.score << endl;
    }
    
    cout << endl;
}

// ==================== 练习2：字符串流操作答案 ====================

void solution2_StringStream() {
    cout << "=== 练习2答案：字符串流操作 ===" << endl;
    
    string data = "张三 20 95.5,李四 19 87.25,王五 21 92.125";
    
    struct Student {
        string name;
        int age;
        double score;
    };
    
    vector<Student> students;
    
    // 使用字符串流解析
    stringstream ss(data);
    string studentStr;
    
    while (getline(ss, studentStr, ',')) {
        stringstream ss2(studentStr);
        Student s;
        ss2 >> s.name >> s.age >> s.score;
        students.push_back(s);
    }
    
    // 输出解析结果
    cout << "解析结果：" << endl;
    double total = 0;
    for (const auto& s : students) {
        cout << s.name << " " << s.age << " " << fixed << setprecision(2) << s.score << endl;
        total += s.score;
    }
    
    cout << "学生人数: " << students.size() << endl;
    cout << "平均成绩: " << fixed << setprecision(2) << total / students.size() << endl;
    
    cout << endl;
}

// ==================== 练习3：文件操作答案 ====================

void solution3_FileOperations() {
    cout << "=== 练习3答案：文件读写操作 ===" << endl;
    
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
    ofstream outFile("students.txt");
    if (!outFile) {
        cout << "无法创建输出文件！" << endl;
        return;
    }
    
    outFile << left << setw(12) << "姓名" 
            << right << setw(6) << "年龄" 
            << setw(10) << "成绩" << endl;
    outFile << setfill('-') << setw(28) << "" << setfill(' ') << endl;
    
    for (const auto& s : students) {
        outFile << left << setw(12) << s.name
                << right << setw(6) << s.age
                << fixed << setprecision(2) << setw(10) << s.score << endl;
    }
    outFile.close();
    
    cout << "数据已写入 students.txt" << endl;
    
    // 从文件读取
    ifstream inFile("students.txt");
    if (!inFile) {
        cout << "无法打开输入文件！" << endl;
        return;
    }
    
    string line;
    vector<Student> readStudents;
    int lineCount = 0;
    
    while (getline(inFile, line)) {
        lineCount++;
        if (lineCount <= 2) continue; // 跳过标题行和分割线
        
        stringstream ss(line);
        Student s;
        ss >> s.name >> s.age >> s.score;
        readStudents.push_back(s);
    }
    inFile.close();
    
    // 统计
    double total = 0;
    cout << "\n从文件读取的数据：" << endl;
    for (const auto& s : readStudents) {
        cout << s.name << " " << s.age << " " << fixed << setprecision(2) << s.score << endl;
        total += s.score;
    }
    
    cout << "文件中的学生人数: " << readStudents.size() << endl;
    cout << "文件中的平均成绩: " << fixed << setprecision(2) << total / readStudents.size() << endl;
    
    cout << endl;
}

// ==================== 练习4：二进制文件操作答案 ====================

void solution4_BinaryFile() {
    cout << "=== 练习4答案：二进制文件操作 ===" << endl;
    
    struct Student {
        char name[20];  // 固定长度用于二进制
        int age;
        double score;
    };
    
    vector<Student> students = {
        {"张三", 20, 95.5},
        {"李四", 19, 87.25},
        {"王五", 21, 92.125}
    };
    
    // 写入二进制文件
    ofstream outFile("students.bin", ios::binary);
    if (!outFile) {
        cout << "无法创建二进制文件！" << endl;
        return;
    }
    
    for (const auto& s : students) {
        outFile.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
    outFile.close();
    
    cout << "数据已写入二进制文件 students.bin" << endl;
    
    // 从二进制文件读取
    ifstream inFile("students.bin", ios::binary);
    if (!inFile) {
        cout << "无法打开二进制文件！" << endl;
        return;
    }
    
    vector<Student> readStudents;
    Student s;
    
    while (inFile.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        readStudents.push_back(s);
    }
    inFile.close();
    
    // 验证数据完整性
    cout << "\n从二进制文件读取的数据：" << endl;
    bool dataIntact = true;
    
    if (readStudents.size() != students.size()) {
        dataIntact = false;
        cout << "❌ 数据数量不匹配！" << endl;
    }
    
    for (size_t i = 0; i < min(readStudents.size(), students.size()); i++) {
        cout << readStudents[i].name << " " << readStudents[i].age << " " 
             << fixed << setprecision(2) << readStudents[i].score << endl;
        
        if (readStudents[i].age != students[i].age || 
            abs(readStudents[i].score - students[i].score) > 0.001) {
            dataIntact = false;
        }
    }
    
    if (dataIntact) {
        cout << "✅ 数据完整性验证通过！" << endl;
    } else {
        cout << "❌ 数据完整性验证失败！" << endl;
    }
    
    cout << endl;
}

// ==================== 练习5：自定义控制符答案 ====================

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

// 自定义颜色控制符（Windows）
ostream& redText(ostream& os) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_INTENSITY);
    return os;
}

ostream& greenText(ostream& os) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    return os;
}

ostream& blueText(ostream& os) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    return os;
}

ostream& whiteText(ostream& os) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    return os;
}

void solution5_CustomManipulators() {
    cout << "=== 练习5答案：自定义控制符 ===" << endl;
    
    // 测试自定义控制符
    cout << currentTime << "程序开始运行";
    cout << separator;
    
    cout << redText << "这是红色文本" << endl;
    cout << greenText << "这是绿色文本" << endl;
    cout << blueText << "这是蓝色文本" << endl;
    whiteText; // 恢复白色
    
    cout << separator;
    cout << currentTime << "自定义控制符测试完成" << endl;
    
    cout << endl;
}

// ==================== 练习6：学生成绩管理系统答案 ====================

void solution6_StudentManagement() {
    cout << "=== 练习6答案：学生成绩管理系统 ===" << endl;
    
    struct Student {
        string id;
        string name;
        int age;
        double score;
        string grade;
        
        // 计算等级
        void calculateGrade() {
            if (score >= 90) grade = "A";
            else if (score >= 80) grade = "B";
            else if (score >= 70) grade = "C";
            else if (score >= 60) grade = "D";
            else grade = "F";
        }
    };
    
    vector<Student> students;
    const string filename = "student_management.txt";
    
    // 从文件加载数据
    ifstream inFile(filename);
    if (inFile) {
        Student s;
        while (inFile >> s.id >> s.name >> s.age >> s.score) {
            s.calculateGrade();
            students.push_back(s);
        }
        inFile.close();
        cout << "从文件加载了 " << students.size() << " 个学生记录" << endl;
    }
    
    // 主菜单
    while (true) {
        cout << "\n=== 学生成绩管理系统 ===" << endl;
        cout << "1. 添加学生" << endl;
        cout << "2. 显示所有学生" << endl;
        cout << "3. 查询学生" << endl;
        cout << "4. 删除学生" << endl;
        cout << "5. 统计信息" << endl;
        cout << "6. 保存并退出" << endl;
        cout << "请选择: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 1) {
            // 添加学生
            Student s;
            cout << "输入学号: "; cin >> s.id;
            cout << "输入姓名: "; cin >> s.name;
            cout << "输入年龄: "; cin >> s.age;
            cout << "输入成绩: "; cin >> s.score;
            s.calculateGrade();
            students.push_back(s);
            cout << "学生添加成功！" << endl;
            
        } else if (choice == 2) {
            // 显示所有学生
            cout << left << setw(10) << "学号" << setw(10) << "姓名" 
                 << setw(6) << "年龄" << setw(8) << "成绩" << "等级" << endl;
            cout << string(40, '-') << endl;
            
            for (const auto& s : students) {
                cout << left << setw(10) << s.id << setw(10) << s.name
                     << setw(6) << s.age << setw(8) << fixed << setprecision(1) 
                     << s.score << s.grade << endl;
            }
            
        } else if (choice == 3) {
            // 查询学生
            string searchId;
            cout << "输入要查询的学号: "; cin >> searchId;
            
            bool found = false;
            for (const auto& s : students) {
                if (s.id == searchId) {
                    cout << "找到学生: " << s.name << ", 年龄: " << s.age 
                         << ", 成绩: " << s.score << ", 等级: " << s.grade << endl;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "未找到该学生！" << endl;
            
        } else if (choice == 4) {
            // 删除学生
            string deleteId;
            cout << "输入要删除的学号: "; cin >> deleteId;
            
            auto it = remove_if(students.begin(), students.end(),
                [&deleteId](const Student& s) { return s.id == deleteId; });
            
            if (it != students.end()) {
                students.erase(it, students.end());
                cout << "学生删除成功！" << endl;
            } else {
                cout << "未找到该学生！" << endl;
            }
            
        } else if (choice == 5) {
            // 统计信息
            if (students.empty()) {
                cout << "没有学生数据！" << endl;
                continue;
            }
            
            double total = 0;
            int countA = 0, countB = 0, countC = 0, countD = 0, countF = 0;
            
            for (const auto& s : students) {
                total += s.score;
                if (s.grade == "A") countA++;
                else if (s.grade == "B") countB++;
                else if (s.grade == "C") countC++;
                else if (s.grade == "D") countD++;
                else countF++;
            }
            
            cout << "\n=== 统计信息 ===" << endl;
            cout << "学生总数: " << students.size() << endl;
            cout << "平均成绩: " << fixed << setprecision(2) << total / students.size() << endl;
            cout << "成绩分布:" << endl;
            cout << "  A级: " << countA << " 人" << endl;
            cout << "  B级: " << countB << " 人" << endl;
            cout << "  C级: " << countC << " 人" << endl;
            cout << "  D级: " << countD << " 人" << endl;
            cout << "  F级: " << countF << " 人" << endl;
            
        } else if (choice == 6) {
            // 保存并退出
            ofstream outFile(filename);
            if (outFile) {
                for (const auto& s : students) {
                    outFile << s.id << " " << s.name << " " << s.age << " " << s.score << endl;
                }
                outFile.close();
                cout << "数据已保存到文件，再见！" << endl;
            } else {
                cout << "保存文件失败！" << endl;
            }
            break;
            
        } else {
            cout << "无效选择！" << endl;
        }
    }
    
    cout << endl;
}

// ==================== 主函数 ====================

int main() {
    cout << "C++流类练习参考答案" << endl;
    cout << "适合Windows 64位系统" << endl;
    cout << "========================================" << endl;
    
    int choice;
    do {
        cout << "\n请选择查看答案：" << endl;
        cout << "1. 格式化输出和控制符" << endl;
        cout << "2. 字符串流操作" << endl;
        cout << "3. 文件读写操作" << endl;
        cout << "4. 二进制文件操作" << endl;
        cout << "5. 自定义控制符" << endl;
        cout << "6. 学生成绩管理系统" << endl;
        cout << "0. 退出" << endl;
        cout << "请输入选择: ";
        
        cin >> choice;
        cin.ignore(); // 清除输入缓冲区
        
        switch (choice) {
            case 1: solution1_Formatting(); break;
            case 2: solution2_StringStream(); break;
            case 3: solution3_FileOperations(); break;
            case 4: solution4_BinaryFile(); break;
            case 5: solution5_CustomManipulators(); break;
            case 6: solution6_StudentManagement(); break;
            case 0: cout << "再见！" << endl; break;
            default: cout << "无效选择，请重试！" << endl;
        }
    } while (choice != 0);
    
    return 0;
}