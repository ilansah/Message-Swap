# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pthread
LDFLAGS = -pthread

# Target executables
SERVER = server
CLIENT = client

# Object files
COMMON_OBJ = common.o
SERVER_OBJ = server.o
CLIENT_OBJ = client.o

# Default target: build everything
all: $(SERVER) $(CLIENT)

# Build server executable
$(SERVER): $(SERVER_OBJ) $(COMMON_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

# Build client executable
$(CLIENT): $(CLIENT_OBJ) $(COMMON_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

# Compile server.c to object file
$(SERVER_OBJ): server.c common.h
	$(CC) $(CFLAGS) -c server.c

# Compile client.c to object file
$(CLIENT_OBJ): client.c common.h
	$(CC) $(CFLAGS) -c client.c

# Compile common.c to object file
$(COMMON_OBJ): common.c common.h
	$(CC) $(CFLAGS) -c common.c

# Clean build artifacts
clean:
	rm -f $(SERVER) $(CLIENT) *.o

# Phony targets (not actual files)
.PHONY: all clean
