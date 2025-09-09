#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main() {
    int server_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr = { AF_UNIX, "/home/martins/spooky-socket" };
    
    bind(server_socket, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_socket, 5);

    for (;;) {
        int client = accept(server_socket, NULL, NULL);
        char buffer[256];
        buffer[read(client, buffer, 255)] = 0;
        
        printf("Server got: %s\n", buffer);
        write(client, "Spooky reply! 👻\n", 18);
        close(client);
    }
}
