#include <iostream>
using namespace std;

class Client {
   public:
    char serverName; //server name
    static int clientNum; //record the number of clients
    void changeServerName(); //change server name
    void getClientinfo(char sname,int &cnum); //get client info
    //void show(){}
    Client():serverName('A') {
        //clientNum++;
    }
    ~Client(){}

};
