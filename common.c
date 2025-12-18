#include "common.h"

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int create_socket(void) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_exit("ERROR: socket creation failed");
    }
    
    /* Allow socket reuse to avoid "Address already in use" errors */
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        error_exit("ERROR: setsockopt failed");
    }
    
    return sockfd;
}

void setup_address(struct sockaddr_in *addr, const char *ip_address, int port) {
    memset(addr, 0, sizeof(*addr));
    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);
    
    if (ip_address == NULL) {
        /* Server mode: accept connections on any interface */
        addr->sin_addr.s_addr = INADDR_ANY;
    } else {
        /* Client mode: connect to specific IP */
        if (inet_pton(AF_INET, ip_address, &addr->sin_addr) <= 0) {
            error_exit("ERROR: invalid IP address");
        }
    }
}
