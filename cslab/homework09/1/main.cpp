#include <iostream>
#include <fstream>
#include "MyString.h"

using namespace std;

void sortMyString(MyString arr[], int count)
{
	int tmp, max;
	for (int i = 0; i < count - 1; i++)
	{
		max = 0;
		for (int j = 1; j < count - i; j++) //选择排序
		{
			//上次的作业，这里写的是 if (arr[j].compareTo(arr[max]) > 0)
			//这次，希望写成如下更为直观的形式
			//请为 MyString 类重载 > 运算符，返回 bool 值
			if (arr[j] > arr[max])
				max = j;
		}
		arr[count - 1 - i].exchangeWith(arr[max]);
	}
}

int main()
{
	ifstream txtFile("names.txt");
	char txtLine[MyString::CAPACITY];
	MyString myArr[150];
	int count = 0;
	while (txtFile.getline(txtLine, MyString::CAPACITY))
		//上次的作业，这里写的是 myArr[count++].setString(txtLine)
		//这次，希望写成如下更为直观的形式
		//请为 MyString 类重载 = 运算符
		myArr[count++] = txtLine;
	txtFile.close();
	sortMyString(myArr, count);
	for (int i = 0; i < count; i++)
		//针对 cout 重载 << 运算符，把下面这行程序改写为
		cout << myArr[i] << endl;
		//cout << myArr[i].getString() << endl;
	cout << "田佳瑛 2025302114080";
	return 0;
}
