#include <fstream>
#include <iostream>
#include <string>
using namespace std;
const int BUFFER_SIZE = 4096;
int main(int argc, char **argv)
{
    string srcPath = argv[1];
    string dstPath = argv[2];

    ifstream testSrc(srcPath);
    if(!testSrc.is_open()) return 1;
    ifstream testDst(dstPath);
    if (testDst.is_open()) return 1;
    //Only vs can use nocreate / noreplace
    
    std::ifstream inFile(srcPath,std::ios::binary );
    ofstream outFile(dstPath,ios::binary );
    char buffer[BUFFER_SIZE];
    while (true)
    {
        inFile.read(buffer,BUFFER_SIZE);
        streamsize bytes = inFile.gcount();
        if (bytes == 0)
        {
            break;
        }
        outFile.write(buffer,bytes);
    }
    
    inFile.close();
    outFile.close();
    return 0;
}