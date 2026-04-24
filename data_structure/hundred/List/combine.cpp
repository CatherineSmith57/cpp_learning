#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

int main() {
    ListNode* head1 = nullptr;
    ListNode* tail1 = nullptr;
    ListNode* head2 = nullptr;
    ListNode* tail2 = nullptr;
    int val;
    
    while (cin >> val && val != -1) {
        ListNode* node = new ListNode(val);
        if (!head1) {
            head1 = tail1 = node;
        } else {
            tail1->next = node;
            tail1 = node;
        }
    }
    
    while (cin >> val && val != -1) {
        ListNode* node = new ListNode(val);
        if (!head2) {
            head2 = tail2 = node;
        } else {
            tail2->next = node;
            tail2 = node;
        }
    }
    
    ListNode dummy(0);
    ListNode* curr = &dummy;
    
    while (head1 && head2) {
        if (head1->val <= head2->val) {
            curr->next = head1;
            head1 = head1->next;
        } else {
            curr->next = head2;
            head2 = head2->next;
        }
        curr = curr->next;
    }
    
    curr->next = head1 ? head1 : head2;
    
    curr = dummy.next;
    while (curr) {
        cout << curr->val;
        if (curr->next) cout << " ";
        curr = curr->next;
    }
    cout << endl;
    
    return 0;
}
