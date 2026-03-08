#include <iostream>
#include <string>
#include <cstring>
using namespace std;
bool is_palindrome(char num[], int len) {
	for (int i = 0; i < len / 2; i++) {
		if (num[i] != num[len - 1 - i]) {
			return false;
		}
	}
	return true;
}
int main() {
	int N;
    string raw;
	char m[200] = {'.'},_m[200] = {'.'};
	cin >> N;
	cin >> m;
    size_t len = strlen(m);
    if(is_palindrome(m,len)) {cout << "STEP=0"; return 0;}
    unsigned int j = 0;
    for (size_t i = len; i >= 0; i--)
    {
        /* code */
        _m[j++] = m[i]; 
    }
    unsigned int steps = 0;
    while (steps <= 30 && !is_palindrome(m , len))
    {
        int i = 0;
        int x = 0;
        while (m[i]!='.' || x != 0)
        {
            char sum = m[i]+ _m[i] + x - '0';
            m[i] = (sum - '0' - N ) >= 0 ? (sum - '0' - N ) : sum;
            x = sum - m[i] >= 0 ? 1 : 0;
            ++i;
        }
        
        steps++;

    }
    if (steps <= 30)
    {
        cout <<  "STEP=" << steps ;
    }
    else cout << "Impossible!";
    return 0;
}