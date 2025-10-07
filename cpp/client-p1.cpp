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

class ClientP1 {

public:

    ClientP1(string serverIP, string serverPortNumber) {

        // Create socket
        clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (clientSocket == -1) {
            perror("Socket error");
        }

        struct sockaddr_in serverAddress; // To store server info
        serverAddress.sin_family = AF_INET;
        serverAddress.sin_addr.s_addr = inet_addr(serverIP.c_str()); 
        serverAddress.sin_port = htons(stoi(serverPortNumber)); 

        // Connect to server at IP address and port number specified by user
        // Note: client is binded to a port automatically by system
        if (connect(clientSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress)) == -1) {
            perror("Connection error");
            gameEnded = true;
        } else {
            cout << "Connection Successful: port " << ntohs(serverAddress.sin_port) << std::endl;
        }

    };

    ~ClientP1() {
        cout << "Closing socket..."  << endl;
        close(clientSocket);
    };

    bool start() {
        if (gameEnded) { // If client tries to connect before server starts
            return false;
        }
        cout << "Server goes first. You are O" << endl;
        receiveMessageFromServer();
        return true;
    }

    void handleClientMove(int position) {

        if (game.makeMove(position)) {
            serversTurn();
        }
        else { // Wrong move goes back to input validator
            cout << "Try again" << endl;
        }
    };

    bool endOfGame() {
        if (gameEnded) {
            return true;
        }
        return false;
    }  

private:
    int clientSocket;
    TicTacToe game;
    bool gameEnded = false;

    void receiveMessageFromServer() {
        char message;
        if (recv(clientSocket, &message, sizeof(message), 0) <= 0) {
            cout << "Connection terminated prematurely. Ending game" << endl;
            gameEnded = true;
        };
        handleReceivedMessage(message); 
    }

    void handleReceivedMessage(char message) {
        recv(clientSocket, &game, sizeof(game), 0);

        if (message == 't') { 
            cout << "You took long to respond. Connection Timeout" << endl;
            gameEnded = true;
        }
        else { // just draw board if message is 'm'
            if (message == 'd') {
                cout << "Its a draw" << endl;
                gameEnded = true;
            }
            else if (message == 'w') {
                cout << "You lost" <<  endl;
                gameEnded = true;
            }
            else if (message == 'v') {
                cout << "You won" << endl;
                gameEnded = true;
            }
            game.drawBoard();
        }
    }

    void serversTurn() {
        game.switchPlayer(); 
        sendServerGame();
        receiveMessageFromServer();
    }

    void sendServerGame() {
        if (send(clientSocket, &game, sizeof(game), 0) <= 0) {
            cout << "Connection terminated prematurely. Ending game" << endl;
            gameEnded = true;
        };
    }

};

/**
 * Standard input parser for your command line program
 */
void input_parser(ClientP1& client) {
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
        client.handleClientMove(num);
    }
    else {
        cout << "Invalid command" << endl;
    }
    return;
}

int main(int argc, char *argv[])
{   
    if (argc != 3) {
        cout << "Usage: ./p1client <server IP address> <server port number>" << endl;
        return 1;
    }
    
    ClientP1 client(argv[1], argv[2]);

    if (!client.start()) {
        return 0;
    };
    // a read–eval–print loop for standard commands
    while (1){
        if (client.endOfGame()) {
            break;
        }
        
        input_parser(client);
    }
    
    return 0;
}