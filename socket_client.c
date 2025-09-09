#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(int argc, char *argv[]) {
    int client = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr = { AF_UNIX, "/home/martins/spooky-socket" };

    connect(client, (struct sockaddr*)&addr, sizeof(addr));
    write(client, argv[1], strlen(argv[1]));
    
    char buffer[256];
    buffer[read(client, buffer, 255)] = 0;
    printf("Client got: %s\n", buffer);
    close(client);
}
