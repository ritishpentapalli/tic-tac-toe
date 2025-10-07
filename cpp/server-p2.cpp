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
#include <thread>

using namespace std;

struct GameRoom {
    int player1Socket;          
    int player2Socket;       
    int numActivePlayers = 0;   
    TicTacToe game;            
    // This lock need to be acquired before accessing shared variables (e.g., player1Socket, player2Socket, numActivePlayers), and unlocked afterward
};

GameRoom rooms[5];

char checkGameState(TicTacToe game) {
        if (game.isDraw()) {
            return 'd';
        }
        else if (game.hasWinner()) {
            return 'w';
        } 
        else { 
            return 'm';
        }
}

class ServerP2 {

public:
    ServerP2(string serverPortNumber) {
        serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == -1) {
            perror("Socket error");
        }
        
        int val = 1;
        if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val)) == -1) { // Handles socket reuse
            perror("Socket options error");
            close(serverSocket);
        };

        struct sockaddr_in server_addr; // Structure to store server info when binding
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Convert IP address to inet format
        server_addr.sin_port = htons(stoi(serverPortNumber)); // Same but for port number

        // Bind to 127.0.0.1 and port number specified by user
        if (::bind(serverSocket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
            perror("Binding error");
        }

        // Start listening
        if (listen(serverSocket, 1) == -1) { // Note: incoming connections queue size is 1
            perror("Listening error");
        }


        while (1) { // Listen indefinitely for connections
            struct sockaddr_in client; // To store client info
            socklen_t clientSize = sizeof(client);

            int clientSocket = accept(serverSocket, (struct sockaddr *) &client, &clientSize); // Accept client connection
            if (clientSocket == -1) {
            perror("Connection not accepted.");
            }

            struct timeval timeout;
            timeout.tv_sec = 30; 
            timeout.tv_usec = 0;
            if (setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) { // Set timeout to 30sec
                perror("Socket options error");
            };

            thread clientThread(handleNewClient, clientSocket, client);
            clientThread.detach();

        }

    };

    static void handleNewClient(int clientSocket, sockaddr_in clientInfo) {
        
        char clientIP[INET_ADDRSTRLEN]; // To store client IP
        inet_ntop(AF_INET, &clientInfo.sin_addr, clientIP, INET_ADDRSTRLEN); // Convert client IP from network format to string

        cout << "Client connected from IP: " << clientIP << ", Port: " << ntohs(clientInfo.sin_port) << endl;
        
        int roomClientWantsToJoin;
        recv(clientSocket, &roomClientWantsToJoin, sizeof(int), 0);

        if (rooms[roomClientWantsToJoin-1].numActivePlayers == 0) {
            rooms[roomClientWantsToJoin-1].numActivePlayers++;
            rooms[roomClientWantsToJoin-1].player1Socket = clientSocket;
            char joinStatus[3] = "p1";
            send(clientSocket, &joinStatus, sizeof(joinStatus)-1, 0);

            int P2Joined;
            while (1) {
                if (recv(rooms[roomClientWantsToJoin-1].player2Socket, &P2Joined, sizeof(int), 0) > 0) {
                    break;
                }
            }

            if (P2Joined) {
                send(clientSocket, &P2Joined, sizeof(int), 0);
            }

            int P1Move;

            while (1) {
                recv(clientSocket, &P1Move, sizeof(int), 0);
                while (!rooms[roomClientWantsToJoin-1].game.makeMove(P1Move)) {
                    char moveStatus = 'f';
                    send(clientSocket, &moveStatus, sizeof(char), 0);
                    recv(clientSocket, &P1Move, sizeof(int), 0);
                }
                
                char moveStatus = 's';
                send(clientSocket, &moveStatus, sizeof(char), 0);

                char gameState = checkGameState(rooms[roomClientWantsToJoin-1].game);
                send(clientSocket, &gameState, sizeof(char), 0);

                send(rooms[roomClientWantsToJoin-1].player2Socket, &rooms[roomClientWantsToJoin-1].game, sizeof(TicTacToe), 0);
                
                rooms[roomClientWantsToJoin-1].game.switchPlayer();

                int P2Move;
                recv(rooms[roomClientWantsToJoin-1].player2Socket, &P2Move, sizeof(int), 0);
                while (!rooms[roomClientWantsToJoin-1].game.makeMove(P2Move)) {
                    char moveStatus = 'f';
                    send(rooms[roomClientWantsToJoin-1].player2Socket, &moveStatus, sizeof(char), 0);
                    recv(rooms[roomClientWantsToJoin-1].player2Socket, &P2Move, sizeof(int), 0);
                }
                moveStatus = 's';
                send(rooms[roomClientWantsToJoin-1].player2Socket, &moveStatus, sizeof(char), 0);
                gameState = checkGameState(rooms[roomClientWantsToJoin-1].game);
                send(rooms[roomClientWantsToJoin-1].player2Socket, &gameState, sizeof(char), 0);
                send(clientSocket, &rooms[roomClientWantsToJoin-1].game, sizeof(TicTacToe), 0);
                rooms[roomClientWantsToJoin-1].game.switchPlayer();

            }


        }
        else if (rooms[roomClientWantsToJoin-1].numActivePlayers == 1) {
            rooms[roomClientWantsToJoin-1].numActivePlayers++;
            rooms[roomClientWantsToJoin-1].player2Socket = clientSocket;
            char joinStatus[3] = "p2";
            send(clientSocket, &joinStatus, sizeof(joinStatus)-1, 0);
        }
        else if (rooms[roomClientWantsToJoin-1].numActivePlayers == 2) {
            char joinStatus[3] = "rf";
            send(clientSocket, &joinStatus, sizeof(joinStatus)-1, 0);
        }


        
    };

    

    ~ServerP2() {
        cout << "Closing socket..."  << endl;
        close(serverSocket);
    };

private:
    int serverSocket; 
};

int main(int argc, char *argv[])
{   
    if (argc != 2) {
        cout << "Usage: ./p2server <server port number>" << endl;
        return 1;
    }

    ServerP2 server(argv[1]);
    return 0;
}