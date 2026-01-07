// 2026.01.04
// for 1 h !
#include <iostream>
#include <string>
using namespace std;

class Date
{
private:
    int year;
    int month;
    int date;
    bool _year;
public:
    Date(int y,int m,int d):year(y),month(m),date(d),_year(0){
        _year = is_year();
    }
    int getYear(){return year;}
    int getMonth(){return month;}
    int getDate(){return date;}
    string toText();
    string getPreviousDate();
    string getAfterDate();
    int which_month();
    bool is_year();
};
bool Date::is_year(){
        if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
        {
            return 1;
        }
        else return 0;
    }
string Date::toText(){

        char buffer[1024];

        sprintf(buffer,"%04d-%02d-%02d",year,month,date); // width = 2? ok

        return buffer;

}
int Date::which_month(){
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
        return 31;
    else if(month == 2 && _year) return 29;
    else if (month == 2) return 28;
    else return 30;
}
string Date::getAfterDate(){
    const int the_month = which_month();
    if (date < the_month)
    {
        date++;
        return toText();
    }
    else{
        if (month == 12)
        {
            month = 1;
            year++;
            date = 1;
            return toText();
        }
        else{
            
            
            date = 1;
            month++;
            return toText();
        }
    }
    
}
string Date::getPreviousDate(){
    if (date > 1)
    {
        date--;
        return toText();
    }
    else
    {
        if (month == 1)
        {
            month = 12;
            date = 31;
            year--;
            return toText();
        }
        else{
            month--;
            date = which_month();
            return toText();
        }
    }
    
}
int main(){
    int y,m,d;
    cin >> y >> m >> d;
    Date thisDate(y,m,d);
    Date prevD(thisDate);
    Date AftD(thisDate);
    cout << "Date:" << thisDate.toText() 
         << ",Next Day:" << AftD.getAfterDate() 
         << ",Prev Day:" << prevD.getPreviousDate();
}