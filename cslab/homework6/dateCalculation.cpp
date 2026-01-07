#include <iostream>
#include <cstring>

// class Car : public Vehicle {
// 	int passenger;
// public:
// 	Car(int wh, float wt, int pa = 4) : Vehicle(wh, wt) {
// 		passenger = pa;
// 		cout << "新建了一个Car对象" << endl;
// 	}//构造函数
// 	~Car() { cout << "回收了一个Car对象" << endl; }
// 	void printCar() {
// 		cout << "车轮个数: " << wheels << '\t';
// 		cout << "重量: " << weight << '\t';
// 		cout << "载人数: " << passenger << endl;
// 	}
// };



using namespace std;
int main(){
    int year,month,date;
    char str[10];
    cin.getline(str,9,' ');
    int n;
    int add=0;
    cin >> n;
    //cout <<(str[7]-'0')<<endl;
    //cout << n <<endl;

    year = 1000*int(str[0]-'0')+ 100 * int(str[1]-'0') + 10*int(str[2]-'0') + int(str[3]-'0');
    month = 10*int(str[4]-'0') + int(str[5]-'0');
    date = 10*int(str[6]-'0') + int(str[7]-'0');
    while(n)
    {
        if(year%4==0 && year%100!=0 || year%400==0) add = 1;
        if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10)
            {
                if(n == 31-date)
                {
                    date = 31;
                    break;
                }
                if(n > 31-date)
                {
                    date = 1;
                    n-=(32 - date);
                    month++;
                }
                else{
                    date += n;
                    break;
                }
            }
        
        else if (month == 2)
        {

            if(n == 28-date+add)
                {
                    date = 31;
                    break;
                }
                if(n > 28-date+add)
                {
                    date = 1;
                    n-=(29 - date + add);
                    month++;
                }
                else{
                    date += n;
                    break;
                }
        }
        else if (month == 12)
        {
            if(n == 31-date)
                {
                    date = 31;
                    break;
                }
                if(n > 31-date)
                {
                    date = 1;
                    n-=(32 - date);
                    month=1;
                    year++;
                }
                else{
                    date += n;
                    break;
                }
        }
        else 
        {
            if(n == 30-date)
                {
                    date = 30;
                    break;
                }
                if(n > 30-date)
                {
                    date = 1;
                    n-=(31 - date);
                    month++;
                }
                else{
                    date += n;
                    break;
                }
        }
    }
    // int y[4],m[2],d[2];
    // y[0]=year%1000;
    // y[1]=year%100;
    // y[2]=year%10;
    // y[3]=year;

    // m[0]=year%10;
    // m[1]=year;

    // d[0]=year%10;
    // d[1]=year;
    if(year >=10000) cout << "out of limitation!";
    else cout << year << month << date;
    return 0;
}