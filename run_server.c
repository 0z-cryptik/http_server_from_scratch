#include "my_server.h"
#include "string.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_LEN 3000

void launch(struct Server *server) {
  int address_size = sizeof(server->address);
  int client;
  char *response_message = "Hi! this is your captain speaking.";
  int response_message_len = strlen(response_message);

  printf("server running on port %d\n", server->port);

  for (;;) {
    char buffer[BUFFER_LEN] = {0};
    char header[256];
    client = accept(server->socket, (struct sockaddr *)&server->address,
                    (socklen_t *)&address_size);
    ssize_t bytes_read = read(client, buffer, BUFFER_LEN-1);

    if (bytes_read <= 0) {
      close(client);
      continue;
    }

    buffer[bytes_read] = '\0';

    char *cl = strstr(buffer, "Content-Length:");

    if (cl) {
      int content_len = atoi(cl + strlen("Content-Length:"));

      // http headers always end with \r\n\r\n
      char *body_start = strstr(buffer, "\r\n\r\n");

      if (body_start) {
        body_start += 4; // skip the "\r\n\r\n";
        int received_header_len = body_start - buffer;

        int body_bytes_recieved = bytes_read - received_header_len;
        int body_bytes_needed = content_len - body_bytes_recieved;

        while (body_bytes_needed > 0) {
          ssize_t r = read(client, buffer + bytes_read,
                       sizeof(buffer) - bytes_read - 1);

          if (r <= 0)
            break;

          bytes_read += r;
          body_bytes_needed -= r;
          buffer[bytes_read] = '\0';
        }
      }
    }

    printf("\n%s\n", buffer);

    int response_header_len = snprintf(header, sizeof(header),
                                       "HTTP/1.1 200 OK\r\n"
                                       "Content-Type: text/plain\r\n"
                                       "Access-Control-Allow-Origin: *\r\n"
                                       "Content-Length: %d\r\n"
                                       "\r\n",
                                       response_message_len);

    // send header to the client
    write(client, header, response_header_len);
    // then send response
    write(client, response_message, response_message_len);
    close(client);
  }
  close(server->socket); 
}

int main(void) {
  int backlog = 10;
  int port = 8080;
  int domain = AF_INET;
  int service = SOCK_STREAM;
  int protocol = 0;
  unsigned long interface = INADDR_ANY;

  struct Server server = server_constructor(domain, service, protocol, port,
                                            interface, backlog, launch);
  server.launch(&server);
  return 0;
}