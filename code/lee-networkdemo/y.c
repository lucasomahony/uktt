#include "y.h"

#define MAX_DATA_SIZE  256

void serve_welcome_response(int the_connection)
{
    char buffer[32];          // buffer to hold the client's name

    memset(buffer, 0, 32);    // Clear the buffer for receiving

    // Send the query to the client...
    write(the_connection, "Please enter your name: ", 24);

    // Get the client's name...
    read(the_connection, buffer, MAX_DATA_SIZE);

    // Print the received message locally...
    printf("Message received: ");
    printf(buffer);
    printf("\n");

    // Send the message back to the client to welcome them...
    write(the_connection, "Welcome ", 8);      // Send 8 characters 
    write(the_connection, buffer, strlen(buffer));

    return;
}

void handle_user_input(int the_connection)
{
    char user_input[16];      // New buffer vulnerable to overflow

    memset(user_input, 0, 16); // Clear the buffer for receiving

    // Send a message to the client...
    write(the_connection, "Enter your J number: ", 21);

    // Get the J number from the client...
    read(the_connection, user_input, MAX_DATA_SIZE);

    // Print the received input locally...
    printf("J number received: ");
    printf(user_input);
    printf("\n");

    // Send a confirmation message back to the client...
    write(the_connection, "J number received: ", 19);
    write(the_connection, user_input, strlen(user_input));
}

int server_loop(int port_number)
{
    int  sockfd, newsockfd;
    char some_space[48];

    // Establish a socket for this server to listen on...
    sockfd = create_socket(port_number);

    for (;;) {   // Loop forever

        // Accept a new connection - get a 'new socket fd' to handle it...
        newsockfd = accept_connection(sockfd);

        // Serve the client with the welcome response
        serve_welcome_response(newsockfd);

        // Handle additional user input with another vulnerable buffer
        handle_user_input(newsockfd);

        // We've now finished with this 'new socket file descriptor'
        close(newsockfd);
    }
}

int main(int argc, char *argv[])
{
    char some_space[64];
    int port_number;

    if (argc < 2) {
        printf("ERROR: no port provided\n");
        exit(-1);
    }
    else
    {
        // Get the port number as provided on the command line...
        port_number = atoi(argv[1]);

        server_loop(port_number);
    }
}
