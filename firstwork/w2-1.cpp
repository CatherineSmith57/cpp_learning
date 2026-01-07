#include <iostream>
using namespace std;
int main(){
    int s=0,i=1;
/*    do{
        s+=i;
        i++;
    }while(i<=10);
*/
    for (int j=1;j<=10;j++){
        s+=j;
    }

    cout << s << endl;
    return 0;
}