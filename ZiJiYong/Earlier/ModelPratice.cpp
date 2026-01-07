#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

template <typename T>
T FindMax(const vector<T>& container) {
    auto first = container.begin();
    auto last = container.end();
    auto max = *first;
    if(!container.empty())
    {
        for (; first != last; ++first)
        {
            if(*first > max) max = *first;
        }
        return max;
    }
    else
    {
        cout << "The container is empty!" << endl;
        //return max;
        return T();
    }
}


int main(){
    
    vector<int> b = {8,1026,1120,217,727,726};

    cout << "Welcome to FindMax." << endl;
    getchar();
    cout << "Good Luck!" << endl;
    getchar();
    cout << "How many objects do you want to put in?" << endl;
    getchar();
    cout << "Please input an integer." << endl;
    int n;
    cin >> n;
    cout << "Please input " << n <<" integer." << endl;

    
    for(int i=0;i<n;i++)
    {
        int x;
        cin >> x;
        b.push_back(x);
    }
    vector<string> a = {"Hesitation","Exhaustion", "Future","Dream" , "Terminator"};
    //string a[3] = {"Hello","Exhaustion", "Future"};
    cout << " 'T' is string. " << endl;
    cout << FindMax (a) << endl;

    
    cout << " 'T' is int. " << endl;
    cout << FindMax (b) << endl;
    return 0;
}