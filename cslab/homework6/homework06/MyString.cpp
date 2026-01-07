#include "MyString.h"
#include <cctype>

// 要求：把本对象和otherString对象的c数组内容交换
// Requirement: Swap the content of the c arrays between this object and the otherString object.
void MyString::exchangeWith(MyString &otherString)
{
	// todo 请填写程序
	// Please implement the program.
	MyString cha;
	for(int i=0;i<=CAPACITY;i++)
	{
		cha.c[i] = otherString.c[i];
		otherString.c[i] = c[i];
		c[i] = cha.c[i];
	}
	// Updated!!!
	
	// int i=0;
	// while(otherString.c[i]!='\0' && c[i] != '\0') // 名字长短不一样
	// {
		
	// 	i++;
	// }
	// int end;
	// end = i;
	// if(otherString.c[i]=='\0') //otherString 更短
	// {
	// 	while( c[i] != '\0')
	// 	{
	// 		otherString.c[i] = c[i];
	// 		i++;
	// 	}
	// 	otherString.c[i] = '\0';
	// 	c[end] = '\0';
	// }

	// else if(c[i]=='\0') //c 更短
	// {
	// 	while(otherString.c[i]!='\0')
	// 	{
	// 		c[i] = otherString.c[i];
	// 		i++;
	// 	}
	// 	c[i] = '\0';	
	// 	otherString.c[end] = '\0';
	// }
	// else 
	// {
	// 	c[end] = '\0';
	// 	otherString.c[end] = '\0';
	// }
	//ok , got it
}

//要求：把本对象和otherString对象的c数组逐字符比较
//1）比较规则同英文词典排序规则
//2）如果本对象字符串应排在otherString的前面，则返回一负数
//3）如果本对象字符串应排在otherString的后面，则返回一正数
//4）如果两个字符串完全相同，则返回0
//注意：字符串以'\0'结尾，"Jack"应排在"Jackson"前面
// Requirement: Compare the content of the c arrays between this object and the otherString object.
// 1) The comparison rules are the same as the English dictionary sorting rules.
// 2) If the string of this object should be placed before the otherString, return a negative number.
// 3) If the string of this object should be placed after the otherString, return a positive number.
// 4) If two strings are the same, return 0.
// Note: The string ends with '\0', "Jack" should be placed before
int MyString::compareTo(MyString &otherString)
{
	// todo 请填写程序
	// Please implement the program.
	int i=0;
	while(c[i]!='\0' && otherString.c[i]!='\0')
	{
		char cc,oc;
		cc = c[i];
		oc = otherString.c[i];
		// 检查大小写情况 - 大写字母排在小写字母前面
		if (isupper(cc) && islower(oc)) {
			return -1; // 本字符串大写，应排在前面
		} 
		else if (islower(cc) && isupper(oc)) {
			return 1; // 本字符串小写，应排在后面
		}
		
		cc = tolower(c[i]);
		oc = tolower(otherString.c[i]);
		return cc-oc;
		i++;
 	}
	if(c[i]!='\0'&& otherString.c[i]=='\0') return 1;
	else if(c[i]=='\0'&& otherString.c[i]!='\0') return -1;
	return 0;
	// ok!
}

// 要求：把s中的字符逐个复制到本对象的c数组
// 注意：字符串以'\0'结尾，复制到'\0'即可停止
// Requirement: Copy each character from s to the c array of this object.
// Note: Strings are null-terminated. Stop copying when '\0' is encountered.
void MyString::setString(char s[])
{
	// todo 请填写程序
	// Please implement the program.
	int i=0;
	while(s[i]!='\0'&& i<CAPACITY)
	{
		this->c[i] = s[i];
		i++;
		
	}
	c[i]='\0';//at last it should be ended.
		//ok , got it
}
