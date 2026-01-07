




#include <iostream>
#include <set>

using namespace std;

class People
{
private:
    int year;
    int month;
    int date;
    string name;
    int rank;
public:
    int getRANK() const {return rank;}
    string getNAME() const {return name;}
    int getYEAR() const {return year;}
    int getMONTH() const {return month;}
    int getDATE() const {return date;}
    People(string n ,int y = 1,int m = 1,int d = 1 , int j = 1):
        name (n) ,year(y) , month(m) ,date(d) , rank(j)  {}
    ~People(){}
    bool operator< (const People& other) const
    {
        if (this->getMONTH() == other.getMONTH())
        {
            if (this->getDATE() == other.getDATE())
            {
                return !(this->getRANK() < other.getRANK());
            }
            
            return this->getDATE() < other.getDATE();
        }
        else return this->getMONTH() < other.getMONTH();
        
    }
};


int main(){
    int n;
    cin >> n;
    multiset< pair<int , People > > box;
    for (int i = 0; i < n; i++)
    {
        string name ;
        int y, m , d ,j = i;
        //scanf("%s%d%d%d" , &name ,&y ,&m ,&d);
        cin >> name >> y >> m >> d;
        People p(name,y,m,d ,j);
        box.insert(make_pair (p.getYEAR(),p) );
    }
    for (auto i : box)
    {
        People p = i.second;
        cout << p.getNAME() << '\n'; 
    }
    
}