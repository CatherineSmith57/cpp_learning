//shit! i didn't learn c language !

#include <stdio.h>
//#include <iostream>
//#include <iomanip>
//using namespace std;
int main(){
    double e;
    //cin >> e;
    scanf("%lf",&e);
    double rst1 = 1, rst2 = 1;
    double n = 1.0;
    do
    {
        rst1 = rst2;
        rst2 =   (4*n*n / (2*n-1) / (2*n+1) ) * rst2;
        ++n;

    } while (2 * rst2 < e);
    if (2 * rst1 < e && 2 * rst2 > e)
    {
        //cout << ios::showpoint(7) << rst1;
        rst1 *= 2;
        int a = n-2;
        printf("%.7lf %d" , rst1 , a);

    }
    
    
}