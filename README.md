- - - - - - - - - - - - - - - - - - - - - - - - - - - - -
Name : Ritish Pentapalli  
SID : 1761658  
CCID : pentapal  
- - - - - - - - - - - - - - - - - - - - - - - - - - - - -

Language Used: C++ (both parts)

## PART 1

### Protocal Design / Game Flow

Upon a successful connection, both the server as well as client print out a string stating the same. 
The game begins as soon as the client connects to the server. 

The server always performs the first move. 
After each of the server's move, it checks the game's current state (win, draw, neither) [1] and sends the client one of 5 unique char type messages, each representing a different outcome. The client performs an action based on the message received (refer to table) <br>


| Case | Message | Type | Description | Action taken by client (upon receiving) | Action taken by server (after sending) | Note |
| ----------- | ----------- | ----------- | ----------- | ----------- | ------------ | ----------- |
| 1 | game | TicTacToe | Game object | Do one of <br> - Perform client's move (preceding message = m) <br> - Steps 2 and 3 of cases 3, 4 or 5 (preceding message = d, w, or v) | Wait to receive game from client | Not followed by another message | 
| 2 | m | char | Make move | Receive game | Send game | Followed by a message containing game |
| 3 | d | char | Draw | 1.Receive game <br> 2. Inform client game has drawn <br> 3. End game | 1. Send game <br> 2. End game | Followed by a message containing game |
| 4 | w | char | Server won | 1. Receive game <br> 2. Inform client they have won <br> 3. End game | 1. Send game <br> 2. End game | Followed by a message containing game |
| 5 | v | char | Client won | 1. Receive game <br> 2. Inform client they have lost <br> 3. End game | 1. Send game <br> 2. End game | Followed by a message containing game |
| 6 | t | char | Connection timeout | 1. Inform player connection has timed out <br> 2. End game | End game | Not followed by another message |

Note: The above 6 are the only kinds of messages sent from the server to the client.  <br><br>



As mentioned in the table, a 'm' implies that the game has not ended yet, and the client needs to play their move. The client's move is handled by the input parser, and once their move has been played, they send a game message to the server.

****Note: The only kind of message the client sends the server is of type game****

Upon receiving the game from the client, the server checks the current game state, and does one of the following 
- If current game state is win, server sends the client a 'v' message followed by game message
  - Note: We are sure the client has won when they send a v because if the server was winner, it would send the client a 'w' and not receive anything (refer [1] and case 4 in table)
- If current game is draw, server sends the client a 'd' message followed by game message
- If current game state is neither, server sends the client a 'm' message followed by game message

To summarize, the server performs a move and sends the client a char type message followed by the game and the client responds by performing a move and sending the server a game type message. This goes back and forth until
  - The client takes too long (> 30 seconds) to respond, in which case the server sends a message 't' denoting a connection timeout and ends the connection.
  - There is an unexpected disconnection, in which case both the server and client independently print a string stating the same, and close their sockets
  - Game draws or someone wins, and game ends (refer table)
 
  #### Invalid Moves

Syntactically invalid moves are rejected by the input parser. Syntactically correct but contextually incorrect comes (for example, MARK 10, or MARK 5 where 5 has already been marked) result in both the server as well as client to prompt the user to try again.

In the case where the client does not respond within 30 seconds, the server sends it a 't' message indicating connection timeout, and ends the connection.

Note: If either the server or client enter a syntactically valid move while waiting for their turn (ie when they dont have a > prompting a response), the input parser will use that move as its input when its their turn.


## PART 2

Couldn't finish part 2 or write up the protocol for it :(
The main functions work in that it creates rooms, allows clients to play and tells when they won but I couldn't implement alot of the error handling and connection timeout in time.
Also, if you are examining my code for part 2, sorry for the absolute mess it is. I jammed as much as I could to make things work so the protocol is unnecessarily convoluted and very unintuitive







