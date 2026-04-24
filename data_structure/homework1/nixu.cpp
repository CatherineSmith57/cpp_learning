#include <iostream>
#include <string>
using namespace std;

bool is_num(char c);
bool is_letter(char c);
char cases[101];

bool is_valid(char c)
{
    if (is_num(c) || is_letter(c) || c == '.')
        return true;
    else return false;
    
}

bool is_num(char c){
    if (c - '0' >= 0 && c - '9' <= 0)
        return true;
    else return false;
    
}

bool is_letter(char c){
    if (c - 'A' >= 0 && c - 'z' <= 0)
        return true;
    else return false;
    
}

char supervise(string str){
    bool number = 0, letter = 0;
    if (str.length() < 6)
        return 's';
    for (int i = 0; i < str.length(); i++)
    {
        if (!is_valid(str[i]))
            return 'i';
        if (is_num(str[i]))
            number = 1;
        if(is_letter(str[i]))
            letter = 1;
    }   
    if (!number)
        return 'n';
    if (!letter)
        return 'l';
    return 'g';
}

int main(){
    int n;
    cin >> n;
    string password;
    for (int i = 1; i <= n; i++)
    {
        cin >> password;
        char x = supervise(password);
        switch (x)
        {
        case 'g': //good
            cout << "Your password is wan mei." << endl;
            break;
        case 's': //short
            cout << "Your password is tai duan le." << endl;
            break;
        case 'i': //invalid
            cout << "Your password is tai luan le." << endl;
            break;
        case 'n': //no num
            cout << "Your password needs shu zi." << endl;
            break;
        case 'l': //no letter
            cout << "Your password needs zi mu." << endl;
            break;
        default:
            break;
        }
    }
        
    return 0;
}