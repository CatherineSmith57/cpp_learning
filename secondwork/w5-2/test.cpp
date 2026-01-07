#include "client.h"
int main(){
    Client Nove;
    Nove.getClientinfo('A',Client::clientNum);

    Client Veky(Nove);
    Veky.changeServerName();
    Veky.getClientinfo(Veky.serverName,Client::clientNum);
    return 0;
}