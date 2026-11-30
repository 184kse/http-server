#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <server.h>
#include <stdlib.h>
#include "http.h"
#include "utils.h"

int create_listen_socket(int port)
{
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd < 0) {
		perror("socket");
		return -1;
	}

	int opt = 1;
	setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	addr.sin_port = htons(port);

	if (bind(fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
		perror("bind");
		close(fd);
		return -1;
	}

	if (listen(fd, 10) < 0) {
		perror("listen");
		close(fd);
		return -1;
	}

	return fd;
}

static void handle_client(int client_fd)
{
    char buf[4096];
    ssize_t n = read(client_fd, buf, sizeof(buf) - 1);
    if (n <= 0)
        return;
    buf[n] = '\0';

    http_request req;
    if (parse_request(buf, &req) < 0) {
        send_error(client_fd, 400);
        return;
    }

    if (strcmp(req.method, "GET") != 0) {
        send_error(client_fd, 405);
        return;
    }

    char path[512];
    if (strcmp(req.path, "/") == 0)
        snprintf(path, sizeof(path), "www/index.html");
    else
        snprintf(path, sizeof(path), "www%s", req.path);

    size_t len;
    char* body = read_file(path, &len);
    if (body == NULL) {
        send_error(client_fd, 404);
        return;
    }

    send_response(client_fd, 200, get_mime_type(path), body, len);
    free(body);
}

void run_server(int listen_fd)
{
    while (1) {
        int client_fd = accept(listen_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }
        handle_client(client_fd);
        close(client_fd);
    }
}