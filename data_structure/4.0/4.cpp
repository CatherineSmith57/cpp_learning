// KMP multipletimes

#include <iostream>
#include <string>
using namespace std;

int Next[999999] = {0};
void getNext(string model){ //  also KMP 求最大公共前后缀
    Next[0] = -1;
    long long j = 0;
    long long k = -1;     // when k == -1, the index of main string should be updated,and k too
    while (j < model.length())      //求所有的元素的最大公共前后缀
    {
        if (k == -1 || model[j] == model[k])
        {
            j++;
            k++;
            Next[j] = k;        //公共前后缀算到下一个人头上
        }
        else k = Next[k];       //k回退 reduce comparing times
    }
}
int main(){
    string mainstr,modelstr;
    cin >> modelstr >> mainstr;
    int lenm = mainstr.length();
    int lenmd = modelstr.length();
    long long i = 0;
    long long j = 0;
    int cnt = 0;
    getNext(modelstr);
    while (i < lenm) //just find one example
    {
        if (j == -1 || mainstr[i] == modelstr[j])
        {
            i++;
            j++;
        }
        else j = Next[j];
        if (j == lenmd)
        {
            cnt++;
            j = Next[j];
        }
    }
    cout << cnt;
    return 0;
}