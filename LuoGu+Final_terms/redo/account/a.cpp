#include "account.h"
#include <iostream>
using namespace std;

// 静态成员变量初始化：所有账户的总金额初始为0
double SavingsAccount::total = 0.0;

// 构造函数：初始化账户基本信息，输出账户创建信息
SavingsAccount::SavingsAccount(int date, int id, double rate)
    : id(id), balance(0.0), rate(rate), lastDate(date), accumulation(0.0) {
    cout << date << " #" << id << " is created" << endl;
}

// 私有成员函数：记录账目变动（核心逻辑）
void SavingsAccount::record(int date, double amount) {
    // 1. 更新余额累积值（截至当前日期）
    accumulation = accumulate(date);
    // 2. 更新最后一次余额变动的日期
    lastDate = date;
    // 3. 更新当前余额
    balance += amount;
    // 4. 更新所有账户的总金额
    total += amount;
    // 5. 输出账目变动信息（日期 账户号 变动金额 当前余额）
    cout << date << " #" << id << " " << amount << " " << balance << endl;
}

// 公有成员函数：存款操作
void SavingsAccount::deposit(int date, double amount) {
    // 存款金额为正，直接调用record记录
    record(date, amount);
}

// 公有成员函数：取款操作
void SavingsAccount::withdraw(int date, double amount) {
    // 取款金额为负，调用record记录（传入-amount）
    record(date, -amount);
}

// 公有成员函数：结算利息
void SavingsAccount::settle(int date) {
    // 1. 计算截至结算日的余额累积值
    double acc = accumulate(date);
    // 2. 计算利息：累积值 × 年利率 ÷ 365（日均余额 × 年利率）
    double interest = acc * rate / 365;
    // 3. 利息大于0时才记录（避免浮点精度导致的极小值）
    if (interest > 1e-9) {
        record(date, interest);
    }
    // 4. 重置累积值和最后变动日期（为下一年计息做准备）
    accumulation = 0.0;
    lastDate = date;
}

// 公有成员函数：显示账户余额信息
void SavingsAccount::show() const {
    cout << "#" << id << " Balance:" << balance;
}