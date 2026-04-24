#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

int steps[8][2] = {
    -1,-2,
    1,-2,
    -1,2,
    1,2,
    -2,-1,
    -2,1,
    2,-1,
    2,1
};
int mg[8][8];
struct knight
{
    string pos;
    knight* prev;
    knight(string po): pos(po) {};
    void display(string s);
};
queue<knight*> box;

void knight::display(string s){
    knight* k = box.front();
    int cnt = 0;
    //cout << k->pos;
    while (k->pos != s)
    {
        cnt++;
        k = k->prev;
    }
    cout << cnt;
}

void findPath(string s,string e)
{
    knight* nk = new knight(s);
    box.push(nk);
    knight* b0 = box.front();
    mg[s[0] - 'a'][s[1] - '1'] = -1;
    while (!box.empty() && box.front()->pos != e)
    {
        b0 = box.front();
        box.pop();
        string np = b0->pos;
        for (size_t i = 0; i < 8; i++)
        {
            np = b0->pos;
            np[0] += steps[i][0];
            np[1] += steps[i][1];
            if (np[0] >= 'a' && np[0] <= 'h' && np[1] >= '1' && np[1] <= '8' && mg[np[0] - 'a'][np[1] - '1'] == 0)
            {
                knight* b1 = new knight(np);
                b1->prev = b0;
                box.push(b1);
                mg[np[0] - 'a'][np[1] - '1'] = -1;
            }
            
        }
        //cout << b0->pos << endl;
    }
    
}
int main(){
    string  start,end;
    cin >> start >> end;
    findPath(start,end);
    //if(box.empty()) cout << "1";
    box.front()->display(start);
    return 0;
}
