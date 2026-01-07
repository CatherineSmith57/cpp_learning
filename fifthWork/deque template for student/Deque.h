#ifndef _DEQUE_H
#define _DEQUE_H

#include <iostream>
using namespace std;

template <class T>
class Deque
{
	//请填写程序
	public:
		Deque()
		{
			rootCapacity = ARR_SIZE;
			rootArr = new T *[rootCapacity];
			rootFrontIndex = rootCapacity >> 1;
			rootBackIndex = rootFrontIndex;
			rootArr[rootFrontIndex] = new T[ARR_SIZE];
			indexOfFront = -1;
			indexOfBack = -1;
			

		}
		~Deque(){
			for (int i = rootBackIndex; i <= rootFrontIndex; i++)
			{
				delete[] rootArr[i];
				rootArr[i] = nullptr; //
			}
			delete[] rootArr;
			rootArr = nullptr;
		}
		void pushFront(T *);
		void pushBack(T *);
		void showInfo(bool);
		T* popFront();
		T* popBack();
	private:
		T** rootArr;
		int indexOfFront;
		int rootFrontIndex;
		void expandArr();

		int rootBackIndex;
		int indexOfBack;

		void addFrontArr();
		void removeFrontArr();
		void addBackArr();
		void removeBackArr();

		int rootCapacity;

		const int ARR_SIZE = 16;

};

//请填写程序

template <class T>
void Deque<T>::pushFront(T *s){
	//1.empty, insert in the middle
	if(rootBackIndex == rootFrontIndex &&  indexOfFront < 0)
	{
		indexOfFront = ARR_SIZE >> 1;
		indexOfBack = indexOfFront;
		rootArr[rootFrontIndex][indexOfFront] = *s;

	}
	//2. common
	else if (indexOfFront < ARR_SIZE-1)
	{
		++indexOfFront;
		rootArr[rootFrontIndex][indexOfFront] = *s;

	}
	//3.current space is full
	else{
		addFrontArr();
		indexOfFront = 0;
		rootArr[rootFrontIndex][indexOfFront] = *s;
	}
	
}

template <class T>
void Deque<T>::pushBack(T *s){
	//1.empty, insert in the middle
	if(rootBackIndex == rootFrontIndex && indexOfBack < 0)
	{
		
		indexOfBack = ARR_SIZE >> 1;
		indexOfFront = indexOfBack;
		rootArr[rootBackIndex][indexOfBack] = *s; //why not coincide?

	}
	//2. common
	else if (indexOfBack > 0)
	{
		--indexOfBack;
		rootArr[rootBackIndex][indexOfBack] = *s;

	}
	//3.current space is full
	else{
		addBackArr();
        indexOfBack = ARR_SIZE - 1;
		rootArr[rootBackIndex][indexOfBack] = *s;
	}
	
}

template <class T>
void Deque<T>::showInfo(bool val){

	// too comlpex
	// trouble?

	if(val) {
		int i = indexOfFront;
		int root = rootFrontIndex;
		for ( ; i >= 0; --i)
		{
			if(rootArr[root][i].id != 0) // import
				cout << rootArr[root][i] << endl ;
		}
		--root;
		for( ; root >= rootBackIndex ; --root)
		{
			for (i = ARR_SIZE-1 ; i >= 0; --i)
				if(  rootArr[root][i].id != 0)
					cout << rootArr[root][i] << endl ;
				//else break;
		}
	}
	else{
		int i = indexOfBack;
		int root = rootBackIndex;
		for ( ; i <= ARR_SIZE-1; ++i)
		{
			if( rootArr[root][i].id != 0)
				cout << rootArr[root][i] << endl ;
		}
		++root;
		for( ; root <= rootFrontIndex ; ++root)
		{
			for (i = 0 ; i <= ARR_SIZE-1; ++i)
				if(rootArr[root][i].id != 0)
					cout << rootArr[root][i] << endl ;
				//else break;
		}
	}
}

template <class T>
T* Deque<T>::popFront(){
	//if it is empty
	if (rootFrontIndex == rootBackIndex && indexOfFront == -1 && indexOfBack == -1)
		return nullptr;
	else if (rootFrontIndex == rootBackIndex && indexOfFront == indexOfBack && indexOfFront >=0)
	{
		T* result = &rootArr[rootFrontIndex][indexOfFront];
		//rootArr[rootFrontIndex][indexOfFront] = nullptr;
		indexOfFront = -1;
		indexOfBack = -1; 
		//remove
		return result;
	}
	else
	{
		T* result = &rootArr[rootFrontIndex][indexOfFront];
		if (indexOfFront == 0)
		{
			//rootArr[rootFrontIndex][indexOfFront] = nullptr;
			removeFrontArr();
		
		}
		else{
			
			//rootArr[rootFrontIndex][indexOfFront] = nullptr;
			--indexOfFront;
		}
		return result;
	}
}

template <class T>
T* Deque<T>::popBack(){
	//null
	if (rootFrontIndex == rootBackIndex && indexOfFront == -1 && indexOfBack == -1)
		return nullptr;
	//the last one of all
	else if (rootFrontIndex == rootBackIndex && indexOfFront == indexOfBack && indexOfFront >=0)
	{

		T* result = &rootArr[rootFrontIndex][indexOfBack];
		//rootArr[rootFrontIndex][indexOfBack] = nullptr;
		indexOfFront = -1;
		indexOfBack = -1; 
		//remove
		return result;
	}
	//the last one of a box
	else
	{
		T* result = &rootArr[rootBackIndex][indexOfBack];
		if (indexOfBack == ARR_SIZE-1)
		{
			//rootArr[rootBackIndex][indexOfBack] = nullptr;
			removeBackArr(); // good
		}
		else {
			
			//rootArr[rootBackIndex][indexOfBack] = nullptr;
			++indexOfBack;
			
		}
		return result;
	}
	
}
template <class T>
void Deque<T>::expandArr(){
	T **newRootArr = new T *[rootCapacity * 2];
    int amountOfRootElement = rootFrontIndex - rootBackIndex + 1;
    int newRootBackIndex = (rootCapacity * 2 - amountOfRootElement) >> 1;//使对称
    for (int i = 0; i < amountOfRootElement; i++)
        newRootArr[newRootBackIndex + i] = rootArr[rootBackIndex + i]; //调整到中间
    rootBackIndex = newRootBackIndex;//调整位置 中间
    rootFrontIndex = newRootBackIndex + amountOfRootElement - 1;//调整位置 中间
    delete[] rootArr;//释放旧的根数组
    rootArr = newRootArr;//使用新的根数组
    rootCapacity *= 2;//扩容
}

//前方的边际数组已满，需调用本函数增加新的数组作为前方边际数组
template <class T>
void Deque<T>::addFrontArr()
{
    if (rootFrontIndex == rootCapacity - 1) //前方指针顶到头了
        expandArr();//扩容
    rootFrontIndex++;//前方指针前移
    rootArr[rootFrontIndex] = new T[ARR_SIZE];//开辟一个新的边际数组（前方）,有16个元素
    indexOfFront = -1;   //有了新的前方边际数组，但暂无元素，置为负
	// 初始化每个元素（默认：id=0, age=0, sex=false）
    for (int i = 0; i < ARR_SIZE; ++i)
    {
        rootArr[rootFrontIndex][i].id = 0;
        rootArr[rootFrontIndex][i].age = 0;
        rootArr[rootFrontIndex][i].sex = true;
    }
}

//后方的边际数组已满，需调用本函数增加新的数组作为后方边际数组
template <class T>
void Deque<T>::addBackArr() //this is good ,dynamic expansion
{
    if (rootBackIndex == 0) //后方指针顶到头了
        expandArr();
    rootBackIndex--;//后方指针后移
    rootArr[rootBackIndex] = new T[ARR_SIZE];
    indexOfBack = -1;    //有了新的后方边际数组，但暂无元素，置为负
	for (int i = 0; i < ARR_SIZE; ++i)
    {
        rootArr[rootBackIndex][i].id = 0;
        rootArr[rootBackIndex][i].age = 0;
        rootArr[rootBackIndex][i].sex = true;
    }
}

//前方的边际数组剩最后一个元素，再弹出，则调用本函数将前方边际数组回撤一步
//例外：如果边际数组是最后一个数组，即使其元素清空了，也保留该数组而不调用本函数
template <class T>
void Deque<T>::removeFrontArr()
{
    delete[] rootArr[rootFrontIndex];//释放前方边际数组
    rootFrontIndex--;//前方指针后移
    indexOfFront = ARR_SIZE - 1;//回到前一个边际数组的最后一个元素位置 16-1=15
}

//后方的边际数组剩最后一个元素，再弹出，则调用本函数将后方边际数组回撤一步
//例外：如果边际数组是最后一个数组，即使其元素清空了，也保留该数组而不调用本函数
template <class T>
void Deque<T>::removeBackArr()
{
    delete[] rootArr[rootBackIndex];
    rootBackIndex++;
    indexOfBack = 0;
}

#endif
