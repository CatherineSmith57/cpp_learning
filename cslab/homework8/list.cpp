#include <iostream>
#include <cstdlib>
#include <time.h>
using namespace std;

//#define LARGE_AMOUNT

#ifdef LARGE_AMOUNT
#define LOOP_COUNT 40000
#else
#define LOOP_COUNT 40
#endif

struct Student
{
	int id;
	bool sex;
	char name[64];
	Student *next;
};

Student *head = nullptr;

void addStudentToList(Student *s)
{
	if (head == nullptr)
	{
		head = s;
		s->next = nullptr;
	}
	else if (s->id <= head->id)
	{
		s->next = head;
		head = s;
	}
	else
	{
		Student *f1 = head->next, *f2 = head;
		//请填写程序
		bool f = 0;
		while(f1 != nullptr && (s->id < f2->id || s->id > f1->id)) // f2->id < s->id < f1->id
		{
			if(f1 != nullptr && f1->next != nullptr)
			{
				f1 = f1->next;
				f2 = f2->next;
			}
			else
			{
				f = 1;
				break;
			}
		}
		if (f && f1 == nullptr) //只有一个元素
		{
			f2->next = s;
			s->next = nullptr;
		}
		else if(f) // elements >= 3
		{
			f1->next = s;
			s->next = nullptr;
		}
		else // in the middle part
		{
			s->next = f1;
			f2->next = s;
		}
		//以上两个分支都不成立，说明head指向某个元素，且s的id大于头元素id
		//现有数组已排好序，s应该插入到什么位置，才能维持顺序？
		//f1和f2分别指向链表中两个相邻的元素，这对于“插入”操作有什么帮助？
	}
}

int main()
{
	cout << "list" << endl;
	clock_t startTime, endTime;
	startTime = clock();
	for (int i = 0; i < LOOP_COUNT; i++)
	{
		Student *s = new Student;
		s->id = rand();
		addStudentToList(s);
	}
	endTime = clock();

#ifndef LARGE_AMOUNT
	cout << "注释掉" << endl;
	for (Student *p = head; p != nullptr; p = p->next)
		cout << p->id << " --> ";
	cout << endl;
#endif

	Student *q, *p = head;
	while (p != nullptr)
	{
		q = p;
		p = p->next;
		delete q;
	}

	cout << "Time cost: " << endTime - startTime << endl;
	cout << "田佳瑛 2025302114080" ;
	return 0;
}
