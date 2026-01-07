//Updated on 12.27 , 2025

#include <iostream>
using namespace std;

//大小写转换
void trans1(char c)
{
    if(c>='a' && c<='z')
        c = c - ('a' - 'A');
    cout << c;
}

void trans2(char c)
{
    if(c>='A' && c<='Z')
        c = c + ('a' - 'A');
    cout << c;
}

int main (){
    char ch1,ch;
    
    bool new_word_start = 0; // 新单词开始状态
    ch=getchar();
    trans1(ch);
    while((ch=getchar()) != '.')//遇见.停止读取
        {
            if (ch == ' ')
                new_word_start = 1;
            if (new_word_start)
            {
                cout << " ";
                ch=getchar();
                trans1(ch);
                new_word_start = 0;
            }
            else{
                trans2(ch);
            }
        }
        cout <<".";   
        

    
    return 0;
}

