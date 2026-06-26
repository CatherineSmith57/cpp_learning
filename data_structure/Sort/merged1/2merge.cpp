/*有一个含n（n<=200000）个整数的无序序列，采用链表的二路归并排序实现递增排序

【输入形式】

一行字符串，包含多个整数，每个数之间用空格分开。

【输出形式】

递增排序的结果，每个数之间用空格分开。

【样例输入】

9 4 7 6 2 5 8 1 3

【样例输出】

1 2 3 4 5 6 7 8 9

【样例说明】

测试数据的文件名为in.txt，输出文件名为out.txt

【评分标准】

该题目有10个测试用例，每通过一个测试用例得10分*/

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

void appendNode(ListNode*& head, ListNode*& tail, int value)
{
    ListNode* node = new ListNode(value);
    if (head == nullptr)
    {
        head = tail = node;
    }
    else
    {
        tail->next = node;
        tail = node;
    }
}

ListNode* buildListFromLine(const string& line)
{
    stringstream ss(line);
    int x;
    ListNode* head = nullptr;
    ListNode* tail = nullptr;

    while (ss >> x)
    {
        appendNode(head, tail, x);
    }

    return head;
}

ListNode* mergeTwoSortedLists(ListNode* a, ListNode* b)
{
    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (a != nullptr && b != nullptr)
    {
        // TODO: 每次选较小结点接到 tail 后面，并向前推进对应链表
    }

    // TODO: 把未处理完的剩余链表直接接到 tail 后面

    return dummy.next;
}

ListNode* splitMiddle(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return nullptr;
    }

    ListNode* slow = head;
    ListNode* fast = head->next;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    ListNode* second = slow->next;
    slow->next = nullptr;
    return second;
}

ListNode* mergeSortList(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode* second = splitMiddle(head);

    // TODO: 分别递归排序左右两段
    ListNode* leftSorted = head;
    ListNode* rightSorted = second;

    // TODO: 合并两个有序链表，并返回新表头
    return head;
}

void printList(ListNode* head)
{
    bool first = true;
    while (head != nullptr)
    {
        if (!first)
        {
            cout << " ";
        }
        cout << head->val;
        first = false;
        head = head->next;
    }
    cout << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    getline(cin, line);

    ListNode* head = buildListFromLine(line);
    head = mergeSortList(head);
    printList(head);

    return 0;
}
