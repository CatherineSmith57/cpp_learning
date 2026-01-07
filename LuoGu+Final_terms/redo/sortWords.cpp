//12.31
// around 6 min

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <set>
using namespace std;
int main(){
    ifstream fin("sortWords.in");
    string str;
    set<string> box;
    while (getline(fin , str))
    {
        box.insert(str);
    }
    ofstream fout("sortWords.out");
    for(auto i : box)
    {
        fout << i << endl;
    }
    fin.close();
    fout.close();
}



