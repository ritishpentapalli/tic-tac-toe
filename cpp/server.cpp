#include <string>
#include "ttt.h"
#include <iostream>
#include <sstream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;


void input_parser() {
    char command[16]; 
    cin.getline(command, 16);
    istringstream stream(command);
    string cmd;
    int num;
    if (!(stream >> cmd >> num) || !stream.eof()) {
        cout << "Invalid command" << endl;
        return;
    }
    if (cmd == "MARK") {

    }  
    else {
        cout << "Invalid command" << endl;
    }
    return;
}

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == -1) {
            perror("Socket error");
        }

        int val = 1;
        if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val)) == -1) {
            perror("Socket options error");
            close(serverSocket);
        };

        struct sockaddr_in server_addr; // structure to store server info when binding
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // convert IP address to inet format
        server_addr.sin_port = htons(10002); // same but for port number

        // Bind to 127.0.0.1 and port number specified by user
        if (bind(serverSocket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
            perror("Binding error");
        }

        // Start listening
        if (listen(serverSocket, 1) == -1) {
            perror("Listening error");
        }

        struct sockaddr_in client; // to store client info
        socklen_t clientSize = sizeof(client);

        int clientSocket = accept(serverSocket, (struct sockaddr *) &client, &clientSize);
        if (clientSocket == -1) {
            perror("Connection not accepted.");
        }

        char clientIP[INET_ADDRSTRLEN]; // to store client IP
        inet_ntop(AF_INET, &client.sin_addr, clientIP, INET_ADDRSTRLEN); // convert client IP from network format to string

        cout << "Client connected from IP: " << clientIP << ", Port: " << ntohs(client.sin_port) << std::endl;

        while(true) {
            char message;
            recv(clientSocket, &message, sizeof(message), 0);
            cout << "> ";
            input_parser();
        }
}




recv(clientSocket, reinterpret_cast<char*>(&game), sizeof(game), 0);
recv(clientSocket, &message, sizeof(message), 0);

send(clientSocket, &message, sizeof(message), 0)
send(clientSocket, reinterpret_cast<char*>(&game), sizeof(game), 0)