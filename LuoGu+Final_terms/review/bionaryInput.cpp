// 26.1.5

#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

int main(){
    ifstream fin("bionaryInput.in",ios_base::binary);
    ofstream fout("bionaryInput.out" , ios_base::binary);
    string line;
    while (getline(fin,line)) //不对吧这个得用二进制读取
    {
        string word;
        istringstream strline(line);
        while (getline(strline,word))
        {
            if (word.length() < 8)
            {
                fout.write(reinterpret_cast<char *>word,sizeof(word));
            }
            
        }
        
    }
    //我不手动关文件可以吗
    //不会用read
}