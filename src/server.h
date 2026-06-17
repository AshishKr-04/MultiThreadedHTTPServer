#pragma once 

#include<winsock2.h>
#include<ws2tcpip.h>
#include<iostream>

#pragma comment(lib,"ws2_32.lib")

class Server{

    private:
    int port;
    SOCKET serverSocket;


    public:

    Server(int port);
    ~Server();

    bool initialize();
    void start();
    

};