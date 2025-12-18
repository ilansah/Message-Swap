#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

/* Configuration constants */
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define MAX_PENDING 10

/* Function prototypes */

/**
 * Print error message and exit program
 * @param msg Error message to display
 */
void error_exit(const char *msg);

/**
 * Create a TCP socket with error checking
 * @return Socket file descriptor
 */
int create_socket(void);

/**
 * Setup a sockaddr_in structure
 * @param addr Pointer to sockaddr_in structure to initialize
 * @param ip_address IP address string (NULL for INADDR_ANY)
 * @param port Port number
 */
void setup_address(struct sockaddr_in *addr, const char *ip_address, int port);

#endif /* COMMON_H */
