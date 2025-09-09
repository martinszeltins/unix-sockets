#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/home/martins/spooky-socket"

int main(int argc, char *argv[]) {
    int client_socket = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un server_address = {
        .sun_family = AF_UNIX,
        .sun_path   = SOCKET_PATH
    };

    connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    
    char * message = argv[1];
    write(client_socket, message, strlen(message));
    
    char buffer[256];
    int bytes = read(client_socket, buffer, sizeof(buffer)-1);

    buffer[bytes] = 0;
    printf("Client got: %s\n", buffer);
    close(client_socket);
}
