#include <fstream>
#include <string>
#include <set>

using namespace std;

int main()
{
	multiset<string> ms;
	ifstream inFile("names.txt");
	ofstream outFile("output.txt");
	string txtLine;
	while (getline(inFile, txtLine))
	{
		//请填写程序
		ms.insert(txtLine);

	}
	multiset<string>::const_iterator it;
	int i = 1;
	// auto it;
	for ( it = ms.cbegin() ; it != ms.cend(); it++,i++)
	{
		outFile << i << " : " <<  *it << endl;
	}
	
	//请填写程序
	inFile.close();
	outFile.close();
	return 0;
}
