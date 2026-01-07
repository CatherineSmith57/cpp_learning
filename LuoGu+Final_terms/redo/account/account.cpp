//2026.1.4 for 1.5+ h 1H 45min？
//anger！

#include "account.h"
#include <iostream>


SavingsAccount::SavingsAccount(int date, int id, double rate):
    id(id),balance(0.0),rate(rate), lastDate(date) ,accumulation(0){
        std::cout << date  << " #" << id << " is created" << std::endl;
}

double SavingsAccount::total = 0.0;

void SavingsAccount::deposit(int date, double amount){
    record(date,amount);
}    //存入现金

void SavingsAccount::withdraw(int date, double amount){
    record(date,-amount);
}  //取出现金
//结算利息
void SavingsAccount::settle(int date){      // ????????????
    double acc = accumulate(date);    
    double interest = acc *rate /365;
    // if (interest > 1e-9) {
    //     record(date, interest);
    // }
    record(date,interest);
    accumulation = 0.0;
}
void SavingsAccount::show() const{
    //printf("#%d %lf",id,balance);
    std::cout << "#" << id << " Balance:" << balance;

}

//记录一笔账，date为日期，amount为金额
void SavingsAccount::record(int date, double amount){
    accumulation = accumulate(date);    
    lastDate = date;
    total += amount;
    balance += amount;
    //printf("%d #%d %lf %lf",date,id,amount,balance);
    std::cout << date << " #" << id << " " << amount << " " << balance << std::endl;

    //std::cout << "\n";
    
    //?   
}