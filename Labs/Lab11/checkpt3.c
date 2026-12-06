/* udp-server.c */

/* UDP SERVER example:
 *
 * -- socket()             create a socket (endpoint) for communication
 * -- bind()               bind to (assign) a specific port number
 *
 * -- getsockname()        get socket "name" -- IP addr, port number, etc.
 *
 * -- recvfrom()/sendto()  receive/send datagrams (similar to read()/write())
 *
 */

/* To test this server, you can use the following
   command-line netcat tool:
                                    port number
                                        v
   bash$ netcat -u linux-new.cs.rpi.edu 12345
         nc        ^^^^^
                   replace with your hostname

   Note that netcat will act as a client to this UDP server...

   The hostname (e.g., linux-new.cs.rpi.edu) can also be
   localhost (127.0.0.1); and the port number must match what
   the server reports.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char **argv)
{
    int sd; /* socket descriptor -- this will actually be in the fd table */

    // Handle command line args
    int port = (argc > 1) ? atoi(*(argv + 1)) : 12345;
    int maxbuffer = (argc > 2) ? atoi(*(argv + 2)) : 32;

    /* create the socket (endpoint) on the server side */
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd == -1)
    {
        perror("socket() failed");
        return EXIT_FAILURE;
    }

    printf("Server-side UDP socket created on descriptor %d\n", sd);

    struct sockaddr_in udp_server;
    int length = sizeof(udp_server);

    udp_server.sin_family = AF_INET; /* IPv4 */

    udp_server.sin_addr.s_addr = htonl(INADDR_ANY);
    /* any remote IP can send us a datagram */

    // Set up port number
    udp_server.sin_port = htons(port); /* htons( 0 ); */
                                       /* for bind(), the 0 here means let the OS assign a port number */

    if (bind(sd, (struct sockaddr *)&udp_server, length) == -1)
    {
        perror("bind() failed");
        return EXIT_FAILURE;
    }

    /* call getsockname() to obtain the port number that was just assigned */
    if (getsockname(sd, (struct sockaddr *)&udp_server, (socklen_t *)&length) == -1)
    {
        perror("getsockname() failed");
        return EXIT_FAILURE;
    }

    printf("UDP server bound to port %d\n", ntohs(udp_server.sin_port));

    /* the code below implements the APPLICATION PROTOCOL */
    while (1)
    {
        // Allocate buffer size memory
        char *buffer = malloc(maxbuffer + 1);
        if (buffer == NULL)
        {
            perror("malloc failed");
            break;
        }

        struct sockaddr_in remote_client;
        int addrlen = sizeof(remote_client);

        /* read a datagram from the remote client side (BLOCKING) */
        int n = recvfrom(sd, buffer, maxbuffer, 0,
                         (struct sockaddr *)&remote_client,
                         (socklen_t *)&addrlen);

        if (n == -1)
        {
            perror("recvfrom() failed");
            free(buffer);
            continue;
        }

        printf("Rcvd datagram from %s port %d\n",
               inet_ntoa(remote_client.sin_addr),
               ntohs(remote_client.sin_port));

        printf("Rcvd %d bytes\n", n);
        *(buffer + n) = '\0'; /* assume this is printable char[] data */
        printf("UDP DATAGRAM RECEIVED: \"%s\"\n", buffer);

        // Count the occurrences of "LAKERS"
        int count = 0;
        for (int i = 0; i <= n - 6; i++)
        {
            if (tolower(*(buffer + i)) == 'l' &&
                tolower(*(buffer + i + 1)) == 'a' &&
                tolower(*(buffer + i + 2)) == 'k' &&
                tolower(*(buffer + i + 3)) == 'e' &&
                tolower(*(buffer + i + 4)) == 'r' &&
                tolower(*(buffer + i + 5)) == 's')
            {
                count++;
            }
        }

        // Variables for the 2-byte short + 4-byte int
        unsigned short count_net = htons((unsigned short)count);
        unsigned int len_net = htonl((unsigned int)n);

        // Response string: 6 bytes
        char *response = malloc(6 * sizeof(char));

        //Copy bytes of byte values
        memcpy(response, &count_net, sizeof(count_net));
        memcpy(response + sizeof(count_net), &len_net, sizeof(len_net));

        printf("UDP DATAGRAM RESPONSE: 0x%04x, 0x%08x\n", count, n);

        int sent = sendto(sd, response, 6, 0,
                          (struct sockaddr *)&remote_client, addrlen);

        if (sent == -1)
        {
            perror("sendto() failed");
        }

        free(buffer);
        free(response);
    }

    close(sd);

    return EXIT_SUCCESS;
}
