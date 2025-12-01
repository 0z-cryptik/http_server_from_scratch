#include "my_server.h"
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

void error_terminate(char *message) {
  perror(message);
  exit(EXIT_FAILURE);
}

struct Server server_constructor(int domain, int service, int protocol,
                                 int port, unsigned long interface, int backlog,
                                 void (*launch)(struct Server *server)) {
  struct Server my_server;

  my_server.domain = domain;
  my_server.service = service;
  my_server.backlog = backlog;
  my_server.interface = interface;
  my_server.port = port;

  my_server.address.sin_family = domain;
  my_server.address.sin_port = htons(port);
  my_server.address.sin_addr.s_addr = htonl(interface);

  my_server.socket = socket(domain, service, protocol);

  if (my_server.socket < 0) {
    error_terminate("Error assigning SOCKET");
  }

  int bind_return =
      bind(my_server.socket, (struct sockaddr *)&my_server.address,
           sizeof(my_server.address));

  if (bind_return < 0) {
    error_terminate("BINDING error");
  }

  if (listen(my_server.socket, my_server.backlog) < 0) {
    error_terminate("LISTEN error");
  }

  my_server.launch = launch;

  return my_server;
}