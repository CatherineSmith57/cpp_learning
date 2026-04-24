#include <fstream>
#include <vector>
#include <iostream>
#include <set>
using namespace std;
struct athlete
{
    int f;
    int s;
    int total;
    //athlete(int ff,int ss):f(ff),s(ss){}
};

int main(){
    int n;
    ifstream fin("in.txt");
    fin >> n;
    vector<athlete> people(n);
    set<int> out;
    for (int i = 0; i < n; i++)
    {
        fin >> people[i].f >> people[i].s;
        
    }
    for (int s = 1; s <= n; s++)
    {
        int m = 0;
        out.clear();
        for (int i = 0; i < n; i++)
        {

            people[i].total = people[i].f + people[i].s *(s-1);
            //cout << people[i].total << endl;
            if (people[i].total > m)
            {
                out.clear();
                out.insert(i+1);
                m = people[i].total;
            }
            
        }
        cout << *out.begin() << " ";    
            
    }

}
    
