#include <fstream>
#include <iostream>
#include <string>
#include <filesystem>
using namespace std;

const int BUFFER_SIZE = 4096;
int main(int argc, char **argv)
{
    string srcPath = argv[1];
    string dstPath = argv[2];

    
    // if (!std::filesystem::exists(srcPath))
    // {
    //     cout << "Source file does not exist!" << endl;
    //     return 1;
    // }
    
    // if (std::filesystem::exists(dstPath))
    // {
    //     cout << "Destination file exists already!" << endl;
    //     return 1;
    // }
    
    //Only vs can use nocreate / noreplace
    
    std::ifstream inFile(srcPath,std::ios::binary );
    ofstream outFile(dstPath,ios::binary );

    std::filesystem::copy(srcPath,dstPath);
    
    inFile.close();
    outFile.close();
    return 0;
}