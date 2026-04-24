#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<int> result;
        for (size_t i = 0; i < nums.size(); i++)
            for (size_t j = i+1; j < nums.size(); j++)
                if(nums[i]+nums[j] == target)
                    {
                        result.push_back(i);
                        result.push_back(j);
                    }
        return result;
    }
};

int main(){
    vector<int> nums;
    int target;
    int num;
    string str;
    ifstream fin("in.txt");
    getline(fin , str);
    fin >> target;
    stringstream line1(str);
    while(line1 >> num)
    {
        nums.push_back(num);
    }
    Solution s;
    vector<int> result = s.twoSum(nums,target);
    if(result.size() != 0)
        // for (size_t i = 0; i < result.size(); i+=2)
        // // for (size_t i = 0; i < 2; i++)
        //     cout << result[i] << " " << result[i+1] << endl;
            cout << result[0] << " " << result[1] << endl;

    else cout << "-1 -1";
}
