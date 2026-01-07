#include <iostream>
#include <cstdlib>
#include <time.h>
using namespace std;

#define LARGE_AMOUNT

#ifdef LARGE_AMOUNT
#define LOOP_COUNT 40000
#else
#define LOOP_COUNT 40
#endif

struct Student
{
	int id;
	int age;
	//bool sex;
	//char name[64];
};

Student *arr = nullptr;
int arrSize = 0;	//数组中元素个数
int arrCapacity = 0;	//数组容量

//当原先的数组已经塞满，就需要调用本函数扩容，以容纳继续插入的元素
void expandArray()
{
	if (arrCapacity == 0)
	{
		arrCapacity = 1;
		arr = new Student[arrCapacity];//At the very beginning
	}
	else
	{
		int newCapacity = arrCapacity * 2;
		Student *newArr = new Student[newCapacity];
		//请填写程序
		
		//上面已新建两倍容量的数组，newArr指向它
		//新数组仍为空，arr仍指向旧的数组，请考虑要做什么
		//copy a new one
		for(int i=0; i < arrSize; i++)
		{
			newArr[i].id = arr[i].id;
			newArr[i].age = arr[i].age;
		}
		delete[] arr;
		arr = newArr;
		arrCapacity = newCapacity;
		
		//done
	}
}

void addStudentToArray(Student *s)
{
	if (arrSize == arrCapacity)
		expandArray();
	int index;
	for (index = 0; index < arrSize; index++)
		if (arr[index].id > s->id)
			break;
	//请填写程序
	// s should be in front of index
	arrSize++;
	for(int i = arrSize-1; i >= index; i--)
	{
		
		arr[i].id = arr[i-1].id;
		arr[i].age = arr[i-1].age;
	}
	//挪位置腾空间
	arr[index].age = s->age;
	arr[index].id = s->id;
	//insert
	//done
	//如果数组已满，上面已经完成扩容，所以此处不必担心容量问题
	//现有数组已排好序，index表示什么？ Answer :下标,学生应该插入的位置
	//找到插入位置后，还要把后面的所有元素向后拉一格，为s腾出格子
}

int main()
{
	cout << "array" << endl;
	clock_t startTime, endTime;
	startTime = clock();
	for (int i = 0; i < LOOP_COUNT; i++)
	{
		Student *s = new Student;
		s->id = rand();
		s->age = 20;
		addStudentToArray(s);
		delete s;
	}
	endTime = clock();

#ifndef LARGE_AMOUNT
	cout << "注释掉" << endl;
	for (int i = 0; i < arrSize; i++)
		cout << arr[i].id << " --> ";
	cout << endl;
#endif

	delete[] arr;

	cout << "Array capacity: " << arrCapacity << endl
		 << "Array size: " << arrSize << endl;
	cout << "Time cost: " << endTime - startTime << endl;
	cout << "田佳瑛 2025302114080" ;
	return 0;
}
