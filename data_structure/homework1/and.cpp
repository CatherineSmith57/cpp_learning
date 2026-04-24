#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <set>
using namespace std;

// struct Node{
//     int val;
//     Node* next;
// };
// struct list
// {
//     int cap;
//     Node* h;
//     Node* t;
// };

// void Qsort(){

// }
// int main(){
//     ifstream fin("in.txt");
//     list *a = new list;
//     string line;
//     a->cap = 0;
//     while (getline(fin,line))
//     {
//         istringstream lineIn(line);
//         int num;
//         while(lineIn >> num)
//         {
//             Node* new_node = new Node;
//             new_node->val = num;
//             if (a->cap == 0)
//             {
//                 a->h = new_node;
//                 new_node->next = nullptr;
//                 a->t = new_node;
//             }
//             else{
//                 new_node->next = a->h;
//                 a->h = new_node;
//             }
//             a->cap++;
//         }
//     }
    
//     a->h;
// }

int main(){
    set<int> s1,s2;
    int m,n;
    int num;
    ifstream fin("in.txt");
    string line;
    getline(fin,line);
    istringstream lineIn(line);
    lineIn >> n >> m;
    getline(fin,line);
    lineIn.clear();
    lineIn.str(line);
    for (size_t i = 0; i < n; i++)
    {
        lineIn >> num;
        s1.insert(num);
    }
    getline(fin,line);
    lineIn.clear();
    lineIn.str(line);
    for (size_t i = 0; i < m; i++)
    {
        lineIn >> num;
        s1.insert(num);
    }
    //set<int> s3 = s1 + s2;
    for(auto i:s1)
        cout << i << " ";
}