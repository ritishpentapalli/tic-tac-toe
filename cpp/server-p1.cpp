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

class ServerP1 {

public:

    ServerP1(string serverPortNumber) {
        //Creates socket, binds to port and starts listening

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
        if (bind(serverSocket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
            perror("Binding error");
        }

        // Start listening
        if (listen(serverSocket, 1) == -1) { // Note: incoming connections queue size is 1
            perror("Listening error");
        }

        struct sockaddr_in client; // To store client info
        socklen_t clientSize = sizeof(client);

        //Accept client connection
        clientSocket = accept(serverSocket, (struct sockaddr *) &client, &clientSize);
        if (clientSocket == -1) {
            perror("Connection not accepted.");
        }

        struct timeval timeout;
        timeout.tv_sec = 30; 
        timeout.tv_usec = 0;
        if (setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) { // Set timeout to 30sec
            perror("Socket options error");
            close(serverSocket);
        };

        char clientIP[INET_ADDRSTRLEN]; // To store client IP
        inet_ntop(AF_INET, &client.sin_addr, clientIP, INET_ADDRSTRLEN); // Convert client IP from network format to string

        cout << "Client connected from IP: " << clientIP << ", Port: " << ntohs(client.sin_port) << endl;

        game = TicTacToe();
        cout << "You go first. You are X" << endl;
    };

    ~ServerP1() {
        cout << "Closing socket..."  << endl;
        close(serverSocket);
    };

    void handleServerMove(int position) {
        if (game.makeMove(position)) {
            char gameState = checkGameState();

            if (gameState == 'm') {
                clientsTurn('m'); // Tell client to make move
            }
            else if (gameState == 'w') {
                cout << "You won" << endl;
                game.drawBoard();
                gameEnded = true;
                clientsTurn('w'); // Tell client you won
            }
            else if (gameState == 'd') {
                cout << "Its a draw" << endl;
                game.drawBoard();
                gameEnded = true;
                clientsTurn('d'); // Tell client you lost 
            }
        }
        else { // Wrong move goes back to input validator
            cout << "Try again" << endl;
        };
    };

    bool endOfGame() {
        if (gameEnded) {
            return true;
        }
        return false;
    }   
    
private:
    int serverSocket;
    int clientSocket;
    bool gameEnded = false;
    TicTacToe game;
    
    void clientsTurn(char message) {
            game.switchPlayer();
            sendClientMessage(message);
            if (!gameEnded) { // If game has ended, cant receive game
                receiveGameAfterClientsTurn();
            }
    }

    void sendClientMessage(char message) {
            if(send(clientSocket, &message, sizeof(message),0) <= 0) {
                cout << "Connection terminated prematurely. Ending game" << endl;
                gameEnded = true;
            }
            if(send(clientSocket, &game, sizeof(game),0) <= 0) {
                cout << "Connection terminated prematurely. Ending game" << endl;
                gameEnded = true;
            }
    }

    void receiveGameAfterClientsTurn() {
        int recvReturnVal = recv(clientSocket, &game, sizeof(game),0);
        if (recvReturnVal == 0) { // Connection timeout
            cout << "Connection terminated prematurely. Ending game" << endl;
            sendClientMessage('t');
            gameEnded = true;
        } 
        else if (recvReturnVal < 1) {
            cout << "Client took too long to respond. Connection timeout." << endl;
                gameEnded = true;
        }
        else {
            game.switchPlayer();
            char gameState = checkGameState(); // First switch is to check if client won
            game.switchPlayer(); // Since server will make move next
            if (gameState == 'm') {
                // goes to input parser
            }
            else if (gameState == 'd') {
                sendClientMessage(gameState);
                cout << "Its a draw" << endl;
            }
            else if (gameState == 'w') {
                sendClientMessage('v');
                cout << "You lost" << endl;
                gameEnded = true;
            }
            game.drawBoard();
        }
    }

    char checkGameState() {
        if (game.isDraw()) {
            return 'd';
        } else if (game.hasWinner()) {
            return 'w';
        } else { 
            return 'm';
        }
    }

};

/**
 * Standard input parser for your command line program
 */

void input_parser(ServerP1& server) {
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
        cout << "valid command: MARK " << num << endl;
        server.handleServerMove(num);
    }  
    else {
        cout << "Invalid command" << endl;
    }
    return;
}


int main(int argc, char *argv[])
{   
    if (argc != 2) {
        cout << "Usage: ./p1server <server port number>" << endl;
        return 1;
    }

    ServerP1 server(argv[1]);

    // a read–eval–print loop for standard commands
    while (1){
        if (server.endOfGame()) {
            break;
        }
        cout << "> ";
        input_parser(server);
    }

    return 0;
}

