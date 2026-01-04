// Exploit target: x01
//   - Lee Speakman, 2021
// Based on stack_ex3 (Remote) / co7605_portfo_ex1
// Enhanced with two buffers, use input buffer length for return message
// Main File
#include "x01.h"

#define I_DATA_SIZE  160
#define O_DATA_SIZE   32


void serve_welcome_response(int the_connection)
{
    int  message_length;
    char o_buffer[O_DATA_SIZE];          // buffer to hold the response
    char i_buffer[I_DATA_SIZE];          // buffer to hold the request

    memset(o_buffer, 0, O_DATA_SIZE);    // Clear the buffer for sending
    memset(i_buffer, 0, I_DATA_SIZE);    // Clear the buffer for recving

    printf("Connected.");

    // Send the query to the client...
    write(the_connection, "Please enter your name: ", 24);
    printf(" Awaiting data...\n");

    // Get the client request...
    message_length = read(the_connection, i_buffer, 1024);  // Oops Explo - too long!

    //
    sprintf(o_buffer, "Message received, %d bytes\n", message_length);
    printf(o_buffer);

    // DEBUG: DUMP Memory:                                      //
    printf("Mem dump:\n");                                      //
    int* x = (int*)&i_buffer[0];                                //
    for (int i = 0; i<80; i+=4) {                               //
        printf("    %08x:  %08x  %08x  %08x  %08x\n",           //
                x+i, *(x+i), *(x+i+1), *(x+i+2), *(x+i+3)); }   //

    // Send the message back to the client to welcome them...
    write(the_connection, o_buffer, message_length);   // Oops Explo - wrong length!

    return;
}


int server_loop(int port_number)
{
    int  sockfd, newsockfd;
    char some_space[48];

    // Establish a socket for this server to listen on...
    sockfd = create_socket(port_number);

    for (;;) {   // Loop forever

        printf("Awaiting connection...\n");
        // Accept a new connection - get a 'new socket fd' to handle it...
        newsockfd = accept_connection(sockfd);

        // serve the client...
        serve_welcome_response(newsockfd);

        // We've now finished with this 'new socket file descriptor'
        close(newsockfd);
        printf("Connection closed.\n\n");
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
