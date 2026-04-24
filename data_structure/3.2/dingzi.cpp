#include <fstream>
#include <vector>
#include <iostream>
using namespace std;

struct athlete {
    int f;
    int s;
    int total;
};

int main() {
    int n;
    ifstream fin("in.txt");
    fin >> n;
    
    vector<athlete> people(n);
    vector<bool> eliminated(n, false);
    
    for (int i = 0; i < n; i++) {
        fin >> people[i].f >> people[i].s;
    }
    
    vector<int> result;
    
    for (int sec = 1; sec <= n; sec++) {
        int maxDist = -1;
        int targetId = n + 1;
        
        for (int i = 0; i < n; i++) {
            if (eliminated[i]) continue;
            
            people[i].total = people[i].f + people[i].s * (sec - 1);
            
            if (people[i].total > maxDist || 
                (people[i].total == maxDist && (i + 1) < targetId)) {
                maxDist = people[i].total;
                targetId = i + 1;
            }
        }
        
        if (targetId <= n) {
            eliminated[targetId - 1] = true;
            result.push_back(targetId);
        }
    }
    
    for (int i = 0; i < result.size(); i++) {
        if (i > 0) cout << " ";
        cout << result[i];
    }
    cout << endl;
    
    return 0;
}