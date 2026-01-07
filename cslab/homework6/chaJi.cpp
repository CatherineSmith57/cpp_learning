#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
bool cue[100];

int main(){
    char s1[100],s2[100],s3[100];
    s3[0] = '\0';
    cin.getline(s1,sizeof(s1));
    cin.getline(s2,sizeof(s2));
    int k=0;
    for (int i=0;i<int(strlen(s2));i++)
    {
        char a,b;
        b = tolower(s2[i]); 
        for (int j=0;j< int(strlen(s1));j++)
        {
            a = tolower(s1[j]);
            if (!cue[j] && a==b)
                cue[j] = 1;
        }
    }

    for (int j=0;j<int(strlen(s1));j++)
        if(!cue[j])
            {
                s3[k] = s1[j];
                k++;
            }
    char min,c;
    //选择排序
//    cout << s3[2] <<endl;
    for (int i=0;i<k;i++)
        {
            int x=0;
            min= '\177';
            for(int j=i;j<k;j++)
            {
                if(s3[j] < min)
                {
                    min = s3[j];
                    x=j;
                }
                
            }
            c = s3[i];
            s3[i] = s3[x];
            s3[x] = c;
            
        }
    if(s3[0]== '\0') cout << "NULL";
    else
        for (int i=0;i<k;i++)
            cout << s3[i];
    
    return 0;
}