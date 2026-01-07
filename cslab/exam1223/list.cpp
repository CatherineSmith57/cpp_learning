#include <iostream>
#include <stdio.h>  
#include <stdlib.h>  
#include <malloc.h>
using namespace std;
//    定义链表中的节点  
typedef struct node  

{  
    int member;                //    节点中的成员  
    struct node *pNext;        //    指向下一个节点的指针  
}Node,*pNode;  

//    函数声明  
pNode CreateList();                 //  创建链表函数,功能为创建1个包含10个整数节点的链表  
void TraverseList(pNode );            //  遍历链表函数，并依次显示链表中的每个元素  
int Del_Node(pNode&,int );        //    删除链表节点,第一个参数是头节点，第二个参数是删除第几个节点 
//    创建链表函数  
pNode CreateList()  
{  int x;
    //pNode p;
    pNode head;
    pNode p = new Node();
    
   for (size_t i = 0; i < 10; i++)
   {    
        cin >> x;
        if (i == 0)
        {
            p->member = x;
            p->pNext = nullptr;
            head = p;
        }
        else{
            pNode p2 = new Node();
            p2->member = x;
            p->pNext = p2;
            p = p2;
            p2->pNext = nullptr;
        }
        
              
        
   }
   return head;

}  
//    遍历链表函数  
void TraverseList(pNode pHead)  
{  
    pNode p = pHead;
    while (p != nullptr)
    {
        cout << p->member << " " ;
        p = p->pNext;
    }
    cout << endl;
    
}  
//    删除链表节点函数  
//    第一个参数是头节点，第二个参数是要删除第几个节点
int Del_Node(pNode& pHead,int del)  
{  
    pNode p1 = pHead;
    pNode p2 = pHead->pNext;
    
    while (p1 != nullptr)
    {
        if (p1->member == del)
        {
            p1 = p2;
            pHead = p1;
            //cout << "#" << pHead->member << "# ";
            if (p2 != nullptr)
                p2 = p2->pNext;
        }
        
        else if (p2 != nullptr && p2->member == del)
            {
                p2 = p2->pNext;
                p1->pNext = p2;
            }
        else if (p2 != nullptr)
        {
            p1 = p2;
            p2 = p2->pNext;
        }
        else break;
        
    }
    return 0 ;
}
void Del_list(pNode phead)
{
    pNode p = phead , p2;
    while (p!= nullptr)
    {
        p2 = p;
        p = p->pNext;
        delete p2;
    }
    
}
int main()  
{  

    pNode pHead = NULL;                //  定义初始化头节点，等价于 struct Node *pHead == NULL  
    int num;                        //    作为Del_Node函数第二个参数       
    int return_val=-1;  

    pHead = CreateList();            //  创建一个非循环单链表，并将该链表的头结点的地址付给pHead  
    //printf("你输入的数据是：");  // 
    
    TraverseList(pHead);    //  调用遍历链表函数  

    //printf("请输入要删除节点的值：");  

    scanf("%d",&num); 
    while(return_val!=0)
        return_val=Del_Node(pHead,num);  


    //printf("操作完成后的数据是：");  

    TraverseList(pHead);  
    Del_list(pHead);
    return 0;  

}  