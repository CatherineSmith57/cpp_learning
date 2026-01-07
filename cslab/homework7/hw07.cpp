#include <iostream>
using namespace std;

void replaceFirstChars(char *arr, char *forUpper, char *forLower, char *forNum/*接下来三个参数用指针传递*/) {
	// todo 请填写程序
	// please fill in the program
	int n=0,l=0,u=0;
	int sum =0;
	char x;
	while(*arr != '\0')
	{
		if(*arr >='0' && *arr <= '9' && n==0)
		{
			x = *arr;
			*arr = *forNum;
			*forNum = x;
			n=1;
			sum++;
		}
		if(*arr >= 'a' && *arr <='z'&& l==0)
		{
			x = *arr;
			*arr = *forLower;
			*forLower = x;
			l=1;
			sum++;
		}
		if(*arr >= 'A' && *arr <='Z' && u==0) 
		{
			x = *arr;
			*arr = *forUpper;
			*forUpper = x;
			u=1;
			sum++;
		}
		if (sum == 3) break;
		arr++;
	}
}

void replaceFirstChars(char arr[],char &forUpper, char &forLower, char &forNum /*接下来三个参数用引用传递*/) {
	// todo 请填写程序
	// please fill in the program
	int n=0,l=0,u=0;
	int i=0;
	int sum =0;
	char x;
	while(arr[i] != '\0')
	{
		if(arr[i] >='0' && arr[i] <= '9' && n==0)
		{
			x = arr[i];
			arr[i] = forNum;
			forNum = x;
			n=1;
			sum++;
		}
		if(arr[i] >= 'a' && arr[i] <='z'&& l==0)
		{
			x = arr[i];
			arr[i] = forLower;
			forLower = x;
			l=1;
			sum++;
		}
		if(arr[i] >= 'A' && arr[i] <='Z' && u==0) 
		{
			x = arr[i];
			arr[i] = forUpper;
			forUpper = x;
			u=1;
			sum++;
		}
		if (sum == 3) break;
		arr++;
	}
}

int main() {
	char str1[] = "*** The 1st sentence for replacement ***";
	char str2[] = "*** 2nd Sentence ***";

	char forUpper1 = '+', forLower1 = '-', forNum1 = '#';
	cout << "Sentence before replacement: " << str1 << endl;
	// todo 请在此处调用 replaceFirstChars() 函数的指针版本
	// Please call the pointer version of the replaceFirstChars() function here
	char *p1,*p2,*p3;
	p1 = &forUpper1;
	p2 = &forLower1;
	p3 = &forNum1;
	replaceFirstChars(str1,p1,p2,p3);
	cout << "Sentence after replacement:  " << str1 << endl
		 << "First Uppercase: " << forUpper1 << endl
		 << "First Lowercase: " << forLower1 << endl
		 << "First Number: " << forNum1 << endl
		 << endl;

	char forUpper2 = '+', forLower2 = '-', forNum2 = '#';
	cout << "Sentence before replacement: " << str2 << endl;
	// todo 请在此处调用 replaceFirstChars() 函数的引用版本
	// Please call the reference version of the replaceFirstChars() function here
	replaceFirstChars(str2,&forUpper2,&forLower2, &forNum2 );
	cout << "Sentence after replacement:  " << str2 << endl
		 << "First Uppercase: " << forUpper2 << endl
		 << "First Lowercase: " << forLower2 << endl
		 << "First Number: " << forNum2 << endl;
	return 0;
}