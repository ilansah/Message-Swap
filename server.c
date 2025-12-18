#include "common.h"

/* Structure to hold a pair of clients for message swapping */
typedef struct {
  int socket1;                /* First client socket */
  int socket2;                /* Second client socket */
  char message1[BUFFER_SIZE]; /* Message from first client */
  char message2[BUFFER_SIZE]; /* Message from second client */
  int ready;                  /* Flag: 1 if pair is complete, 0 if waiting */
  pthread_mutex_t lock;       /* Mutex for thread-safe access */
  pthread_cond_t cond;        /* Condition variable for synchronization */
} client_pair_t;

/* Global pairing structure */
static client_pair_t global_pair = {.socket1 = -1,
                                    .socket2 = -1,
                                    .ready = 0,
                                    .lock = PTHREAD_MUTEX_INITIALIZER,
                                    .cond = PTHREAD_COND_INITIALIZER};

/* Thread argument structure */
typedef struct {
  int client_socket;
} thread_arg_t;

/**
 * Thread function to handle each client connection
 * @param arg Pointer to thread_arg_t structure
 * @return NULL
 */
void *handle_client(void *arg) {
  thread_arg_t *targ = (thread_arg_t *)arg;
  int client_sock = targ->client_socket;
  free(targ); /* Free allocated argument structure */

  char buffer[BUFFER_SIZE];
  memset(buffer, 0, BUFFER_SIZE);

  /* Receive message from client */
  ssize_t bytes_received = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
  if (bytes_received <= 0) {
    if (bytes_received == 0) {
      printf("Client disconnected before sending message\n");
    } else {
      perror("ERROR: recv failed");
    }
    close(client_sock);
    return NULL;
  }

  buffer[bytes_received] = '\0'; /* Null-terminate the message */
  printf("Received message: \"%s\"\n", buffer);

  /* Critical section: attempt to pair with another client */
  pthread_mutex_lock(&global_pair.lock);

  if (global_pair.ready == 0 && global_pair.socket1 == -1) {
    /* First client arrives - wait for partner */
    printf("First client waiting for partner...\n");
    global_pair.socket1 = client_sock;
    strncpy(global_pair.message1, buffer, BUFFER_SIZE - 1);
    global_pair.message1[BUFFER_SIZE - 1] = '\0';

    /* Wait for second client to arrive */
    while (global_pair.ready == 0) {
      pthread_cond_wait(&global_pair.cond, &global_pair.lock);
    }

    /* Second client has arrived and performed the swap */
    /* This thread can now exit */
    pthread_mutex_unlock(&global_pair.lock);

  } else if (global_pair.socket1 != -1 && global_pair.ready == 0) {
    /* Second client arrives - perform the swap */
    printf("Second client arrived - performing message swap...\n");
    global_pair.socket2 = client_sock;
    strncpy(global_pair.message2, buffer, BUFFER_SIZE - 1);
    global_pair.message2[BUFFER_SIZE - 1] = '\0';

    /* Send message2 to client1 (swap) */
    if (send(global_pair.socket1, global_pair.message2,
             strlen(global_pair.message2), 0) < 0) {
      perror("ERROR: send to client1 failed");
    } else {
      printf("Sent \"%s\" to client 1\n", global_pair.message2);
    }

    /* Send message1 to client2 (swap) */
    if (send(global_pair.socket2, global_pair.message1,
             strlen(global_pair.message1), 0) < 0) {
      perror("ERROR: send to client2 failed");
    } else {
      printf("Sent \"%s\" to client 2\n", global_pair.message1);
    }

    /* Close both sockets */
    close(global_pair.socket1);
    close(global_pair.socket2);

    /* Reset the pair for next clients */
    global_pair.socket1 = -1;
    global_pair.socket2 = -1;
    global_pair.ready = 1;

    /* Signal the waiting first client thread */
    pthread_cond_signal(&global_pair.cond);

    pthread_mutex_unlock(&global_pair.lock);

    /* Small delay to ensure first thread wakes up before reset */
    usleep(100000); /* 100ms */

    /* Reset ready flag for next pair */
    pthread_mutex_lock(&global_pair.lock);
    global_pair.ready = 0;
    pthread_mutex_unlock(&global_pair.lock);

    printf("Message swap completed. Ready for next pair.\n\n");
  } else {
    /* Should not happen, but handle gracefully */
    pthread_mutex_unlock(&global_pair.lock);
    close(client_sock);
  }

  return NULL;
}

int main(void) {
  int server_socket;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);

  printf("=== Message Swap Server ===\n");
  printf("Listening on port %d...\n\n", SERVER_PORT);

  /* Create server socket */
  server_socket = create_socket();

  /* Setup server address */
  setup_address(&server_addr, NULL, SERVER_PORT);

  /* Bind socket to address */
  if (bind(server_socket, (struct sockaddr *)&server_addr,
           sizeof(server_addr)) < 0) {
    error_exit("ERROR: bind failed");
  }

  /* Listen for incoming connections */
  if (listen(server_socket, MAX_PENDING) < 0) {
    error_exit("ERROR: listen failed");
  }

  printf("Server ready. Waiting for clients...\n\n");

  /* Main server loop - accept clients and create threads */
  while (1) {
    int client_socket =
        accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
    if (client_socket < 0) {
      perror("ERROR: accept failed");
      continue;
    }

    printf("New client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr),
           ntohs(client_addr.sin_port));

    /* Allocate thread argument */
    thread_arg_t *arg = malloc(sizeof(thread_arg_t));
    if (arg == NULL) {
      perror("ERROR: malloc failed");
      close(client_socket);
      continue;
    }
    arg->client_socket = client_socket;

    /* Create thread to handle client */
    pthread_t thread_id;
    if (pthread_create(&thread_id, NULL, handle_client, arg) != 0) {
      perror("ERROR: pthread_create failed");
      free(arg);
      close(client_socket);
      continue;
    }

    /* Detach thread so resources are automatically freed */
    pthread_detach(thread_id);
  }

  /* Cleanup (never reached in this implementation) */
  close(server_socket);
  pthread_mutex_destroy(&global_pair.lock);
  pthread_cond_destroy(&global_pair.cond);

  return 0;
}
