#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <thread> // Task 2: Required for handling multiple clients

using namespace std;
// This function runs in a separate thread for EACH client
void handle_client(int clientSocket) {
    while (true) {
        char type;
        // Protocol Step 1: Read exactly 1 byte for Type
        if (recv(clientSocket, &type, 1, 0) <= 0) break; 

        int length;
        // Protocol Step 2: Read exactly 4 bytes for Length
        if (recv(clientSocket, &length, sizeof(int), 0) <= 0) break;

        // Protocol Step 3: Read exactly 'length' bytes for Payload
        char* payloadBuffer = new char[length + 1];
        memset(payloadBuffer, 0, length + 1); // Clear buffer to prevent residual data
        if (recv(clientSocket, payloadBuffer, length, 0) <= 0) {
            delete[] payloadBuffer;
            break;
        }

        string message(payloadBuffer);
        cout << "Client [" << type << "]: " << message <<endl;

        // Task 3: If type is '2' and message is PING, reply PONG
        if (type == '2' && message == "PING") {
            std::string response = "PONG";
            int resLen = response.length();
            send(clientSocket, &type, 1, 0);
            send(clientSocket, &resLen, sizeof(resLen), 0);
            send(clientSocket, response.c_str(), resLen, 0);
        }
        delete[] payloadBuffer;
    }
    close(clientSocket); // Release OS resources
}

int main() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    //AF_INET means IPv4 adress(32 bits)
    // SOCK_STREAM means it will use the TCP stream 
    //0 means it should use the protocol that suits this domain + type
    sockaddr_in serverAddress; //struct used to store ip address and port no  
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080); // Convert port to network byte order
    serverAddress.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces

    bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)); // Assign port to socket
    listen(serverSocket, 5); // Start listening for connections
    cout << "Server listening on port 8080..." <<endl<<endl;

    while (true) {
        // Accept new connection (this blocks until someone connects)
        int clientSocket = accept(serverSocket, nullptr, nullptr); 
        cout << "New client connected!" <<endl<<endl;
        // Spawn a thread so the server can go back to accept() immediately
        thread(handle_client, clientSocket).detach(); 
    }
    return 0;
}