//how to use template function
//2025.12.11 16:2? done

#include <iostream>
#include <string>
#include <vector>
#include <iterator>
using namespace std;

template <typename S = int> //解耦！
void swapValue(S &v1,S &v2)
{
    S temp;
    temp = v1;
    v1 = v2;
    v2 = temp;
}

struct  Heart
{
    string person;
};
template <typename T,typename Container>
T findMax(const Container & container)
{
    size_t len = size(container);
    T max_value = container[0];
    
    
    for (size_t i = 0; i < len; i++)
    {
        if(max_value < container[i])
            max_value = container[i];
    }
    
    
    return max_value;
}

int main(){
    //int n1 = 10, n2 =20;
    //template <typename S>
    Heart n1,n2;
    cin >> n1.person >> n2.person;
    cout << "before swapping:" << n1.person  <<" " << n2.person << endl;
    swapValue(n1.person,n2.person);
    cout <<"after swapping:" <<  n1.person << "  " << n2.person << endl ;
    int a[] = {9,5,6,3,8,7};
    int len  = sizeof(a)/sizeof(int);
    int m = findMax<int>(a);
    cout << m;
    //
    vector<string> str = {"iterator","deque","list","algorithm"};
    string s1 = findMax<string>(str);
    cout << "Max of vector<string>: " << s1 << endl;
    return 0;
}