#include "client.h"

int Client::clientNum = 0;


/*Client::~Client(){
    cout << "Server" << serverName << " is closed." << endl;
}*/

void Client::changeServerName(){
    serverName++;
}



void Client::getClientinfo(char sname,int &cnum){
    serverName = sname;
    cnum++;
    cout << "Server Name: " << serverName << ", Client's number " << cnum << endl;
}

//void Client::show(){

//}