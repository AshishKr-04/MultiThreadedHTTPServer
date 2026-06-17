#include "server.h"

Server::Server(int port)
{
    this->port = port;
    serverSocket = INVALID_SOCKET;
}

Server::~Server()
{
    if (serverSocket != INVALID_SOCKET)
    {
        closesocket(serverSocket);
    }

    WSACleanup();
}

bool Server::initialize()
{
    WSADATA wsData;

    if (WSAStartup(MAKEWORD(2, 2), &wsData) != 0)
    {
        std::cout << "WSAStartup Failed\n";
        return false;
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (serverSocket == INVALID_SOCKET)
    {
        std::cout << "Socket Creation Failed\n";
        return false;
    }

    sockaddr_in serverAddr;

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket,
             (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR)
    {
        std::cout << "Bind Failed\n";
        return false;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        std::cout << "Listen Failed\n";
        return false;
    }

    std::cout << "Server Listening On Port "
              << port << std::endl;

    return true;
}

void Server::start()
{
    while (true)
    {
        sockaddr_in clientAddr;
        int clientSize = sizeof(clientAddr);

        SOCKET clientSocket =
            accept(serverSocket,
                   (sockaddr*)&clientAddr,
                   &clientSize);

        if (clientSocket == INVALID_SOCKET)
        {
            std::cout << "Accept Failed\n";
            continue;
        }

        std::cout << "Client Connected\n";

        // Read the incoming client request to clear the socket's receive buffer.
        // If we close a socket with unread data in the buffer, Windows will send a TCP Reset (RST),
        // causing ERR_CONNECTION_ABORTED / ERR_CONNECTION_RESET on the client browser.
        char buffer[4096];
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived > 0)
        {
            buffer[bytesReceived] = '\0';
            // Print a portion of the request for debugging
            std::cout << "--- Received Request ---\n" << buffer << "\n------------------------\n";
        }

        const char* response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Content-Length: 46\r\n"
            "\r\n"
            "<h1>Multi Threaded HTTP Server Running</h1>";

        send(clientSocket,
             response,
             strlen(response),
             0);

        // Gracefully shut down the sending side of the socket before closing
        shutdown(clientSocket, SD_SEND);
        closesocket(clientSocket);
    }
}