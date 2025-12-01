#ifndef server_h
#define server_h

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>

struct Server {
  int domain;
  int service;
  int protocol;
  int port;
  unsigned long interface;
  int backlog;
  struct sockaddr_in address;
  int socket;
  void (*launch)(void);
};

struct Server server_constructor(int domain, int service, int protocol,
                                 int port, unsigned long interface, int backlog,
                                 void (*launch)(void));

void error_terminate(char *message) {
  perror(message);
  exit(EXIT_FAILURE);
}

#endif