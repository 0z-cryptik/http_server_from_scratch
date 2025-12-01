#ifndef server_h
#define server_h

#include <netinet/in.h>

struct Server {
  int domain;
  int service;
  int protocol;
  int port;
  unsigned long interface;
  int backlog;
  struct sockaddr_in address;
  int socket;
  void (*launch)(struct Server *server);
};

struct Server server_constructor(int domain, int service, int protocol,
                                 int port, unsigned long interface, int backlog,
                                 void (*launch)(struct Server *server));

void error_terminate(char *message);

#endif