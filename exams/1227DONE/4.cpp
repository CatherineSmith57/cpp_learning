//12.28
// ！！ 重载< 要用const 修饰重载函数 因为我的元素是multiset类型 不能被改

#include <iostream>
#include <set>
#include <map>
#include <vector>
using namespace std;

class Student {
private:
    int id;         // 学号

    int chinese;    // 语文
    int math;       // 数学
    int english;    // 英语
    int physics;    // 物理
    int chemistry;  // 化学
    int biology;    // 生物
    int total;      // 总分
public:
    Student (int id = 0 , int chinese = 0, int math = 0, int english = 0, int physics = 0, int chemistry = 0, int biology = 0): 
            id(id), chinese(chinese), math(math) , english(english), physics(physics) ,chemistry(chemistry),biology(biology)
            {
                total = chinese + math +english + physics + chemistry + biology;
            }
    inline int getID(){return id;}
    inline int getTOTAL(){return total;}
    friend ostream& operator<< ( ostream & out ,const Student& p)
    {
        out << p.id << ": " << p.chinese << " " << p.math << " " << p.english << " " 
        << p.physics << " " << p.chemistry << " " << p.biology << " " << p.total;
        return out;
    }
    bool operator< (const Student & other) const {
        return this->id < other.id;
    }
};

int main(){
    int sort_method;
    int num;
    cin >> num;
    vector<Student> list;
    for (size_t i = 0; i < num; i++)
    {
        int id ,c , m ,e,phy ,c2 ,b;
        cin >> id >> c >> m >> e >> phy >> c2 >> b;
        Student p(id ,c , m ,e,phy ,c2 ,b);
        list.push_back(p);
    }
    
    cin >> sort_method;
    if (sort_method == 1) //id
    {
        multiset< pair<int,Student> > box;
        for( auto  i : list)
        {
            box.insert({i.getID() , i}); // first ,second  <
        }
        for ( auto i : box )
        {
            cout << i.second << '\n';
        }
        
    }
    else if (sort_method == 2) //total
    {
        multiset< pair<int,Student> > box;
        for( auto  i : list)
        {
            box.insert({i.getTOTAL() , i}); // first ,second  <
        }
        for ( auto i : box )
        {
            cout << i.second << '\n';
        }
    }

    //cout << sort_method;
    
}