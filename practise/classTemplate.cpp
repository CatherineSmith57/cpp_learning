// how to use class template
//2025.12.11 17:13 done


#include <iostream>
using namespace std;


template <typename T>
class Array
{
    private:
        int len;
        T* arr;
    public:
        Array(int l = 4) : len(l) {
            arr = new T[len]();
            
        }
        ~Array(){
            delete[] arr;
            arr = nullptr;
        }
        
        void set(const int &index,const T &value){
            arr[index] = value;
        }
        T get(int index)const;

        int getLength();
        T& operator [] (const int& i){
            return arr[i];
        }
        friend ostream &operator<< (ostream & out ,const Array<T> & x){
            for(int i = 0;i < x.len ; ++i)
                out << x.arr[i] << " ";
            return out;
        }
};

template <typename T>
T Array<T>:: get(int index)const // sure not to change value ??? const function
{
    return arr[index];
}

template <typename T>
int Array<T>::getLength(){
    return len;
}

int main(){
    Array<double> x1(3);
    for (size_t i = 0; i < 3; i++)
    {
        //double x;
        cin >> x1[i];
        //x1.set(i,x);
    }
    x1.set(1,0.8);
    cout << x1.getLength() << endl ;
    cout << x1[1] << endl;
    cout << x1;
}