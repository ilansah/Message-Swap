#include "common.h"

int main(int argc, char *argv[]) {
  int client_socket;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];

  /* Check command-line arguments */
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server_ip> <message>\n", argv[0]);
    fprintf(stderr, "Example: %s 127.0.0.1 \"Bonjour\"\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  const char *server_ip = argv[1];
  const char *message = argv[2];

  /* Validate message length */
  if (strlen(message) >= BUFFER_SIZE) {
    fprintf(stderr, "ERROR: message too long (max %d characters)\n",
            BUFFER_SIZE - 1);
    exit(EXIT_FAILURE);
  }

  printf("=== Message Swap Client ===\n");
  printf("Connecting to server %s:%d...\n", server_ip, SERVER_PORT);

  /* Create client socket */
  client_socket = create_socket();

  /* Setup server address */
  setup_address(&server_addr, server_ip, SERVER_PORT);

  /* Connect to server */
  if (connect(client_socket, (struct sockaddr *)&server_addr,
              sizeof(server_addr)) < 0) {
    error_exit("ERROR: connection failed");
  }

  printf("Connected to server.\n");

  /* Send message to server */
  printf("Sending message: \"%s\"\n", message);
  if (send(client_socket, message, strlen(message), 0) < 0) {
    error_exit("ERROR: send failed");
  }

  printf("Message sent. Waiting for swapped message...\n");

  /* Receive swapped message from server */
  memset(buffer, 0, BUFFER_SIZE);
  ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);

  if (bytes_received < 0) {
    error_exit("ERROR: recv failed");
  } else if (bytes_received == 0) {
    printf("Server closed connection.\n");
  } else {
    buffer[bytes_received] = '\0';
    printf("\n>>> Received swapped message: \"%s\"\n", buffer);
  }

  /* Close connection */
  close(client_socket);
  printf("Connection closed.\n");

  return 0;
}
