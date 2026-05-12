#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool is_valid_block(const string& str, int start, int end) {
    for (int i = start + 1; i <= end; i++) {
        int diff = str[i] - str[i-1];
        if (diff != 0 && diff != 1) {
            return false;
        }
    }
    return true;
}

bool is_good(const string& str){
    int len = str.length();
    if (len == 1) return true;
    
    for (int k = 1; k < len; k++) {
        if (is_valid_block(str, 0, k - 1) && is_valid_block(str, k, len - 1)) {
            return true;
        }
    }
    return false;
}

int main(){
    string raw_str;
    vector<string> result;
    if (!(cin >> raw_str)) return 0;
    
    int len = raw_str.length();
    int cnt = 0;
    for (int i = 0; i < len; i++)
    {
        for (int j = 1; j <= len-i; j++) 
        {
            string sub_str = raw_str.substr(i, j);  
            if (is_good(sub_str))
            {
                cnt++;
                result.push_back(sub_str);
            }
        }
    }
    
    cout << raw_str <<  "有" << cnt <<  "个好串：";
    for (auto i : result)
    {
        cout << i << " ";
    }
    cout << endl;
    return 0;
}