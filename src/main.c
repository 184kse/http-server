#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "server.h"

int main(int argc, char* argv[])
{
    int port = 8080;
    if (argc > 1) {
        port = atoi(argv[1]);
    }
    if (port < 1 || port > 65535) {
        fprintf(stderr, "Port invalide\n");
        return 1;
    }

    int listen_fd = create_listen_socket(port);
    if (listen_fd < 0) {
        return 1;
    }

    printf("Serveur en écoute sur 127.0.0.1:%d\n", port);
    printf("Appuie sur Entrée pour arrêter.\n");
    getchar();

    close(listen_fd);
    return 0;
}