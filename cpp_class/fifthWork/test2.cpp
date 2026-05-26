#include <vector>
#include <algorithm>
#include <cstdlib>
#include <time.h>
#include <iostream>
using namespace std;
struct Student {
	int id;
	int age;
	bool sex;
	char name[64];
};
bool compareStudent(Student &s1, Student &s2) {
	return s1.sex == s2.sex ? s1.id < s2.id : s1.sex < s2.sex;
}
Student arr[40000];
int main() {
	vector<Student> v;
	clock_t time0, time1, time2, time3;
	time0 = clock();
	for (int i = 0; i < 40000; i++) {
		arr[i].id = rand();
		arr[i].age = 20;
		arr[i].sex = (arr[i].id & 1) ? true : false;
		v.push_back(arr[i]);
	}
	time1 = clock();
	sort(v.begin(), v.end(), compareStudent);
	time2 = clock();
	for (int i = 0; i < 39999; i++) {
		Student tmp;
		int max = 0;
		for (int j = 0; j < 39999 - i; j++) {
			if (!compareStudent(arr[j], arr[max]))
				max = j;
		}
		tmp = arr[39999 - i];
		arr[39999 - i] = arr[max];
		arr[max] = tmp;
	}
	time3 = clock();
	cout << "Create and insert: " << time1 - time0 << "ms" << endl;
	cout << "Sort by vector: " << time2 - time1 << "ms" << endl;
	cout << "Sort by selection: " << time3 - time2 << "ms" << endl;
	return 0;
}

// 思考：如果把compareStudent()改成如下，意味着什么？
// bool compareStudent(Student &s1, Student &s2) {
// 	return s1.sex == s2.sex ? s1.id < s2.id : s1.sex < s2.sex;
// }
