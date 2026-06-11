#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
using namespace std;
ifstream fin("in.txt");
ofstream fout("out.txt");
bool BinarySearch(const vector<int>& nums, int target, vector<int>& path)
{
    int left = 0;
    int right = nums.size() - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        path.push_back(nums[mid]);

        if (nums[mid] == target)
            return true;
        else if (target < nums[mid])
            right = mid - 1;
        else
            left = mid + 1;
    }

    return false;
}

void PrintPath(const vector<int>& path)
{
    for (int i = 0; i < path.size(); i++)
    {
        if (i)
            fout << " ";
        fout << path[i];
    }
    fout << endl;
}

vector<int> ReadArray()
{
    // string line;
    // getline(fin, line);

     vector<int> nums;
    // stringstream ss(line);
     int x;

    while (fin >> x)
        nums.push_back(x);

    return nums;
}

int main()
{
    int target;
    
    fin >> target;
    //fin.ignore();   
    //cout << "targ" << target << endl;
    vector<int> nums = ReadArray();

    // for (int i : nums)
    // {
    //     cout << i << " ";
    // }
    // cout << endl;

    vector<int> path;
    bool found = BinarySearch(nums, target, path);

    fout << (found ? "True" : "False") << endl;
    PrintPath(path);

    return 0;
}