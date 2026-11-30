#ifndef SERVER_H
#define SERVER_H

int create_listen_socket(int port);
void run_server(int listen_fd);

#endif