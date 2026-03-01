#include <iostream>
#include <cstring>      // For memset
#include <unistd.h>     // For close()
#include <sys/socket.h> // For socket functions
#include <arpa/inet.h>  // For inet_addr
using namespace std;

int main() {
    // Step 1: Create a socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        cerr << "Failed to create socket!" << endl;
        return -1;
    }

    // Step 2: Define server address
    sockaddr_in serverAddress;            // Structure to store server IP and port
    serverAddress.sin_family = AF_INET;   // IPv4
    serverAddress.sin_port = htons(8080); // Server port (same as server)
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1"); // Server IP (localhost here)

    // Step 3: Connect to server

    // Attempt to connect the client socket to the server address
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        cerr << "Connection to server failed!" << endl;
        return -1;
    }
    cout << "Connected to server at 127.0.0.1:8080" << endl;

    // Step 4: Prepare a message

    // Following the protocol: 1 byte type, 4 bytes length, payload
    char type = '2'; // Example type '2'
    string message = "PING"; // Example message
    int length = message.length(); // Length of payload

    // Step 5: Send the type

    // send() -> sends raw bytes through the socket
    // clientSocket -> the socket to send through
    // &type -> address of the data to send
    // 1 -> number of bytes to send
    // 0 -> flags (default)
    send(clientSocket, &type, 1, 0);

    // Step 6: Send the length
    // Convert length to 4 bytes and send
    send(clientSocket, &length, sizeof(length), 0);

    // Step 7: Send the actual payload
    send(clientSocket, message.c_str(), length, 0);

    cout << "Message sent to server: [" << type << "] " << message << endl;

    // Step 8: Wait for server response
    char responseType;
    int responseLength;

    // Receive 1 byte type
    if (recv(clientSocket, &responseType, 1, 0) <= 0) {
        cerr << "Failed to read response type from server!" << endl;
        close(clientSocket);
        return -1;
    }

    // Receive 4 bytes length
    if (recv(clientSocket, &responseLength, sizeof(responseLength), 0) <= 0) {
        cerr << "Failed to read response length from server!" << endl;
        close(clientSocket);
        return -1;
    }

    // Allocate buffer for payload
    char* responsePayload = new char[responseLength + 1];
    memset(responsePayload, 0, responseLength + 1); // Clear buffer

    // Receive payload
    if (recv(clientSocket, responsePayload, responseLength, 0) <= 0) {
        cerr << "Failed to read response payload from server!" << endl;
        delete[] responsePayload;
        close(clientSocket);
        return -1;
    }

    // Convert to C++ string for convenience
    string responseMessage(responsePayload);
    cout << "Received from server [" << responseType << "]: " << responseMessage << endl;

    delete[] responsePayload; // Free memory

    // Step 9: Close the socket
    close(clientSocket); // Release OS resources

    return 0;
}