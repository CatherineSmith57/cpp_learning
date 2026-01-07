/**/

#include <iostream>
#include <vector>
using namespace std;

template <typename T = int >
class Object{
    public:
        T n[1000000009],final[1000000009];
        //vector<T> final;
        Object(int tt):total(tt){
            //final.resize(100000000001);  // 假设输入的数不超过100000，按需调整
        }
        void sort();
        void show();
        int total;
        //long long int min_val = 10000000002;
        int max_val = 0;
};

template <typename T> // template <typename T = int > 写成这样就不行，说是不能再类模板外面这样用为什么呢？
void Object<T>::sort(){
    // for( int i=0;i < total ; ++i)
    // {
    //     for( int j=i;j < total ; ++j)
    //     {
    //         if(n[j] < min)
    //         {
                
    //             min = n[j];
    //             n[j] = n[i];
    //             n[i] = min;
    //         }
    //     }
    //     min = 10000000002;
    // }
    for( int i=0;i < total ; ++i)
    {
        final[n[i]] = n[i];
        if(n[i] > max_val) max_val = n[i];
    }
        
}
template <typename T> 
    //a default template argument cannot be specified 
    //on the definition of a member of a class template outside the template
void Object<T>::show(){
    for( int i=0;i < max_val ; ++i)
    {
        if(final[i])
        cout << final[i] << " ";
    }
}
int main(){
    int n;
    cin >> n;
    using IntObj = Object<>;
    IntObj ob1(n);
    for(int i = 0; i < n; ++i)
        cin >> ob1.n[i];
    ob1.sort();
    ob1.show();
    return 0;
}