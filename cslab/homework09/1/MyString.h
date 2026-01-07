#ifndef MYSTRING_H  // 建议添加头文件保护（避免重复包含）
#define MYSTRING_H
#endif
#include <iostream>
using namespace std;
class MyString
{

public:
	MyString() {
		c[0] = '\0';
	}
	void exchangeWith(MyString &);
	char *getString() {
		return c;
	}
	static const int CAPACITY = 64;
	bool operator > (MyString &);
	MyString operator = (const char s[]);
	friend ostream &operator <<(ostream &out,MyString arr);

private:
	char c[CAPACITY];	
};
