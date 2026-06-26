#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

Node* merge(Node* a, Node* b) {
    Node dummy(0);
    Node* tail = &dummy;

    while (a && b) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    if (a) tail->next = a;
    if (b) tail->next = b;

    return dummy.next;
}

Node* split(Node* head) {
    if (!head || !head->next) return head;

    Node *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* mid = slow->next;
    slow->next = nullptr;
    return mid;
}

Node* mergeSort(Node* head) {
    if (!head || !head->next) return head;

    Node* mid = split(head);
    Node* left = mergeSort(head);
    Node* right = mergeSort(mid);

    return merge(left, right);
}

int main() {
    ifstream fin("in.txt");
    ofstream fout("out.txt");

    Node* head = nullptr;
    Node* tail = nullptr;

    int x;
    while (fin >> x) {
        Node* node = new Node(x);
        if (!head) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    head = mergeSort(head);

    Node* cur = head;
    while (cur) {
        fout << cur->val;
        if (cur->next) fout << " ";
        cur = cur->next;
    }

    return 0;
}