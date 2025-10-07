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

class ClientP2 {
public:
    bool gameEnded = false;
    bool currentlyInRoom = false;
    int playerNumber;
    bool joinedRoom = false;
    TicTacToe game;

    ClientP2(string serverIP, string serverPortNumber) {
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
        } else {
            cout << "Connection Successful: port " << ntohs(serverAddress.sin_port) << std::endl;
        }
    };

    bool joinRoom(int num) {
        
        int roomClientWantsToJoin = num;
        send(clientSocket, &roomClientWantsToJoin, sizeof(int), 0);
        char joinStatus[3] = {'\0'};
        recv(clientSocket, &joinStatus, sizeof(joinStatus)-1, 0);
        string joinStatusStr(joinStatus);
        if (joinStatusStr == "p1") {
            playerNumber = 1;
            cout << "Joined room " << roomClientWantsToJoin << " as Player 1." << endl;
            joinedRoom = true;
            cout << "Waiting for player 2 to join..." << endl;
            int didP2Join = 0;
            recv(clientSocket, &didP2Join, sizeof(int), 0);
            if (didP2Join) {
                cout << "Player 2 joined" << endl;
                cout << "You go first. You are X" << endl;
            }
            else {cout << "this shouldnt happen" <<endl;}
            return true;
        }
        else if (joinStatusStr == "p2") {
            playerNumber = 2;
            cout << "Joined room " << roomClientWantsToJoin << " as Player 2." << endl;
            joinedRoom = true;
            int P2Joined = 1;
            send(clientSocket, &P2Joined, sizeof(int), 0);
            cout << "Game started. You are O" << endl;
            recv(clientSocket, &game, sizeof(game), 0);
            game.drawBoard();
            return true;
        }
        else if (joinStatusStr == "rf") {
            cout << "Room full! Try another room" << endl;
            return false;
        }
        return false;
    }

    void playMove(int num) {
        int move = num;
        if (send(clientSocket, &move, sizeof(int), 0)) ;
        char moveStatus;
        recv(clientSocket, &moveStatus, sizeof(char), 0);

        if (moveStatus == 's') {
            char gameState;
            recv(clientSocket, &gameState, sizeof(char), 0);
            if (gameState == 'w') {
                cout << "You won" << endl;
                game.drawBoard();
                gameEnded = true;
            }
            else if (gameState == 'd') { 
                cout << "Its a draw" << endl;
                game.drawBoard();
                gameEnded = true;
            }
            else {
            waitForOtherPlayerMove();
            }
        }
        else if (moveStatus == 'f') {
            cout << "Try again" << endl;
        }
    }

    void waitForOtherPlayerMove() {
        
        recv(clientSocket, &game, sizeof(game), 0);
        if (game.hasWinner()) {
            cout << "You lost" << endl;
            gameEnded = true;
        }
        if (game.isDraw()) { 
            cout << "Its a draw" << endl;
            gameEnded = true;
        }
        game.drawBoard();
        
    }

    ~ClientP2() {
        cout << "Closing socket..."  << endl;
        close(clientSocket);
    };
    
    
private:
    int clientSocket;
    

};

/**
 * Standard input parser for your command line program
 */

void input_parser(ClientP2& client) {
    char command[16]; 
    cout << "> ";
    cin.getline(command, 16);
    istringstream stream(command);
    string cmd;
    int num;
    if (!(stream >> cmd >> num) || !stream.eof()) {
        cout << "Invalid command" << endl;
        return;
    }
    if (cmd == "MARK") {
        client.playMove(num);

    }
    else if (cmd == "JOIN") {
        cout << "valid command: JOIN " << num << endl;
        if (client.joinedRoom == true) {
            cout << "Already in a room." << endl;
        }
        else if (!client.joinRoom(num)) {
            // go back to input parser
        }
        
    }
    else {
        cout << "Invalid command" << endl;
    }
    return;
}

int main(int argc, char *argv[])
{   
    if (argc != 3) {
        cout << "Usage: ./p2client <server IP address> <server port number>" << endl;
        return 1;
    }
    
    ClientP2 client(argv[1], argv[2]);
    // a read–eval–print loop for standard commands
    while (1){
        if (client.gameEnded) {
            break;
        }
        input_parser(client);
        // draw the game board as an example response 
    }
    return 0;
}
