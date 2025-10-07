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

            // Create socket
        int clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (clientSocket == -1) {
            perror("Socket error");
        }

        struct sockaddr_in serverAddress; // To store server info
        serverAddress.sin_family = AF_INET;
        serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1"); 
        serverAddress.sin_port = htons(10002); 

        // Connect to server at IP address and port number specified by user
        // Note: client is binded to a port automatically by system
        if (connect(clientSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
            perror("Connection error");
        }

        while(true) {
            cout << "> ";
            input_parser();
            char message = 'm';
            send(clientSocket, &message, sizeof(message), 0);

            
        }
}