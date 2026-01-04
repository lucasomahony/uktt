// Exploit target: x01
//   - Lee Speakman, 2021
// Based on stack_ex3 (Remote) / co7605_portfo_ex1
// Enhanced with two buffers, use input buffer length for return message
// Header File (unmodified from stack_ex3)

#include <stdio.h>       // for printf()
#include <unistd.h>      // for read() and write()
#include <stdlib.h>      // for exit()
#include <string.h>      // for memset() and strlen()

#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

struct sockaddr_in  cli_addr;
unsigned int        clilen = sizeof(cli_addr);


void error(char *msg)
{
    perror(msg);
    exit(1);
}


int create_socket(int portno)
{
    int sockfd;
    struct sockaddr_in serv_addr;
    int b;  // result of bind()

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    memset( (char *) &serv_addr, 0, sizeof(serv_addr));
 
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    b = bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    if (b < 0) error("ERROR on binding");

    listen(sockfd, 5);

    return sockfd;
}


int accept_connection(int sockfd)
{
    return accept( sockfd, (struct sockaddr *) &cli_addr, &clilen);
}
