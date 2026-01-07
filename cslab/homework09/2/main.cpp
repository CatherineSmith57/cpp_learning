#include <iostream>
#include "Triangle.h"
#include "Rectangle.h"
#include "Parallelogram.h"

using namespace std;

int main()
{
	cout << "田佳瑛 2025302114080" <<endl;
	Shape *s;
	char choice = 'a';
	while (choice != 'd')
	{
		cout << "Please input your choice:" << endl
			 << "(a) Triangle" << endl
			 << "(b) Rectangle" << endl
			 << "(c) Parallelogram" << endl
			 << "(d) Quit" << endl;

		cin >> choice;
		if (choice == 'a')
		{
			int lineNum;
			cout << "Please input number of lines: ";
			cin >> lineNum;
			s = new Triangle(lineNum);
			s->draw();
		}
		else if (choice == 'b')
		{
			int lineNum, width;
			cout << "Please input number of lines: ";
			cin >> lineNum;
			cout << "Please input width: ";
			cin >> width;
			s = new Rectangle(lineNum, width);
			s->draw();
		}
		else if (choice == 'c')
		{
			int lineNum, width;
			cout << "Please input number of lines: ";
			cin >> lineNum;
			cout << "Please input width: ";
			cin >> width;
			s = new Parallelogram(lineNum, width);
			s->draw();
		}
		else if (choice == 'd')
		{
			cout << "Bye!" << endl;
			break;
		}
		else
		{
			cout << "Wrong choince!" << endl;
		}
		cout << endl;
	}

	return 0;
}
