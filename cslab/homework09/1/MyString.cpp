#ifndef MYSTRING_CPP
#define MYSTRING_CPP
#endif
#include "MyString.h"
#include <iostream>

using namespace std;
void MyString::exchangeWith(MyString &otherString)
{
	for (int i = 0; i < CAPACITY; i++)
	{
		char tmp;
		tmp = c[i];
		c[i] = otherString.c[i];
		otherString.c[i] = tmp;
	}
}
bool MyString::operator > (MyString &otherString) // >
{
	int i=0;
	while(c[i]!='\0' && otherString.c[i]!='\0')
	{
		
		if(c[i] == otherString.c[i]) i++;
		else if(c[i] < otherString.c[i]) return 0;
		else return 1;
 	}
	if(c[i]!='\0'&& otherString.c[i]=='\0') return 1;
	else if(c[i]=='\0'&& otherString.c[i]!='\0') return 0;
	return 1;
	//老师用的是倒序装数
}
MyString MyString::operator = (const char s[]){ // =
	int i=0;
	while(s[i]!='\0'&& i<CAPACITY)
	{
		this->c[i] = s[i];
		i++;
		
	}
	c[i]='\0';
	return *this;
}
ostream & operator <<(ostream & out,MyString arr){ // <<
	for(int i=0;i< MyString::CAPACITY,arr.c[i] != '\0';i++)
	out << arr.c[i];
	return out;
}