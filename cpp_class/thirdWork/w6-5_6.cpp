//也是见识了什么是复制构造函数
//用了成员初始化列表 不错，记得加：

#include <iostream>
#include <string>
using namespace std;

class Employer{
    public:
        string name,city;
        int streetnum,postcode;
        void show(Employer &w);
        void change_name(string name,Employer &w);
        Employer();
        Employer(const Employer &w);
        //~Employer();
};

Employer::Employer(): city("Sanming"), streetnum(11),postcode(365001) { 

};

Employer::Employer(const Employer &w){  //&w 就是括号的对象 
    //w.change_name("cy",w6);
    //w.name = "cy";
    name = w.name;  //这个直接用的 它的“主人” 是新建立的对象 即 w6
    city = w.city;
    streetnum = w.streetnum;
    postcode = w.postcode;
} //这个真的是用来复制的，复制一个一摸一样的对象吧 这样确实好用 干复制以外的事就不好用了

void Employer::show(Employer &w){
    //cout << w.name << "#" << endl;
    cout << "The worker's name is " << w.name << endl;
    cout << "The worker is from " << w.city <<" , No." << w.streetnum <<" street"<< endl;
    cout << "The postcode is: " << w.postcode<< endl;
    cout << endl;
}

void Employer::change_name(string name,Employer &w)
{
    w.name = name;
    
}

int main(){
    Employer worker1;
    worker1.change_name("tjy",worker1);
    worker1.show(worker1);
    Employer w2,w3,w4,w5;
    w2.change_name("cd",w2);
    w3.change_name("fch",w3);
    w4.change_name("myl",w4);
    w5.change_name("zs",w5);
    w2.show(w2);
    w3.show(w3);
    w4.show(w4);
    w5.show(w5);
    Employer w6(w2); //传进去的是w2
    w6.show(w6);
    return 0;
}