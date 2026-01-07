// 静态数据成员的定义和使用，请说明程序的运行结果。
#include  <iostream>
 using namespace std;
 class Ctype
 {
            
//定义私有的静态数据成员s
    public:
         void Print() ;
         Ctype(int x =0);
    private:
         int a;
         static int s; 
 };
//练习
//静态数据成员
void Ctype::Print() 
{
     cout<<"a="<<++a<<endl;
    cout<<"s="<<++s<<endl;
 }
 Ctype::Ctype (int x=0)
 {
 a=x;
 }
 int Ctype::s=0;   
//静态数据成员必须在类外初始化，前面不能加static
//练习
//静态数据成员
int main( )
 {
 Ctype c1,c2,c3;
 c1.Print();
 c2.Print();
 c3.Print();
 return 0;
 }