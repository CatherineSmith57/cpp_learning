//upgrated 2026.01.04
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include <set>
using namespace std;
int main(int n, char* arg[3]){
    ifstream fin(arg[1]);
    string str;
    set<string> box;
    while (getline(fin , str))
    {
        istringstream istr(str);
        while (istr >> str)
        {
            box.insert(str);
        }
        
    }
    ofstream fout(arg[2]);
    for(auto i : box)
    {
        fout << i << " ";
    }
    fin.close();
    fout.close();
}