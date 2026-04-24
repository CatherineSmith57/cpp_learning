#include<iostream>
#include<fstream>
using namespace std;

int cap = 0;


struct ListNode
{   int val;
    ListNode *next;
    //ListNode(int x):val(x),next(NULL){}
};

class Solution {
public:
    void reorderList(ListNode * head)
    {
        cap++;
        cap /= 2;
        cap--;
        ListNode *cur = head;
        ListNode *pre = nullptr;
    //----------------------------
       // ListNode *hh = head;
        //----------------------------

        while (cap > 0)
        {
            while (cur->next != nullptr)
            {
                pre = cur;
                cur = cur->next;
            }
            pre->next = nullptr;
            ListNode *temp = head->next;
            head->next = cur;
            cur->next = temp;
            head = temp;
            cap--;
                //----------------------------

            // ListNode *h = hh;
            // while (h != nullptr)
            // {
            //     cout << h->val << " " ;
            //     h = h->next;
            // }
            // cout << endl;
                //----------------------------

        }
        
    }
};

int main(){
    ifstream fin("in.txt");
    Solution sol;
    ListNode *h = new ListNode;
    ListNode *t = new ListNode;    
    int num;
    while (fin >> num)
    {
        ListNode *new_node = new ListNode;
        new_node->val = num;
        if (!cap)
        {
            h = new_node;
            h->next = nullptr;
            t = h;   
        }
        else{
            new_node->next = nullptr;
            t->next = new_node;
            t = new_node;
        }
        cap++;
    }
    //----------------------------

    // cout << cap <<'\n';
    // while (h->next != nullptr)
    // {
    //     cout << h->val << " " ;
    //     h = h->next;
    // }
    // cout << endl ;
    //----------------------------
    sol.reorderList(h);
    while (h != nullptr)
    {
        cout << h->val << " " ;
        h = h->next;
    }
    while (h != nullptr)
    {
        ListNode *temp = h;
        h = h->next;
        delete temp;
    }
}