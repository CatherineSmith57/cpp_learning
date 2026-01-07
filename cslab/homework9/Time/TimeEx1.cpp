
#include "Time.h"


int main(){
    Time time1,time2;
    cin >> time1 >> time2;

    time1 += (time2++);

    cout << time1 << endl;

    time1 -= time2;

    cout << time1 << endl;

    ++time2;
    
    cout << time2 << endl;

    time2 += (time1--);


    cout << time2 << endl;//what's the problem?

    --time1;

    cout << time1 << endl;

    cout << (time2 -= time1);
    return 0;
}