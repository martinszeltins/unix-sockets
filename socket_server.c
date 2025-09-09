#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/home/martins/spooky-socket"

int main() {
    int server_socket = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un server_address = {
        .sun_family = AF_UNIX,
        .sun_path   = SOCKET_PATH
    };
    
    bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    listen(server_socket, 5);

    for (;;) {
        int client_socket = accept(server_socket, NULL, NULL);

        char buffer[256];
        int bytes = read(client_socket, buffer, sizeof(buffer) - 1);
        buffer[bytes] = 0;

        printf("Server got: %s\n", buffer);
        write(client_socket, "Spooky reply! 👻\n", 18);
        close(client_socket);
    }
}
