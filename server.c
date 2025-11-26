#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080

void error_terminate(const char *origin) {
  perror(origin);
  exit(EXIT_FAILURE);
}

int main(void) {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);

  if (server_fd < 0) {
    error_terminate("socket");
  }

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;

  int bind_return = bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));

  if (bind_return < 0) {
    error_terminate("bind");
  }

  int listen_return = listen(server_fd, 10);

  if (listen_return < 0) {
    error_terminate("listen");
  }

  printf("Server running on port:%d\n", PORT);

  while (1) {
    int client_fd = accept(server_fd, NULL, NULL);

    if (client_fd < 0) {
      perror("accept");
      continue;
    }

    char buffer[2048] = {0};

    // read chunk 1
    read(client_fd, buffer, sizeof(buffer) - 1);

    int content_length = 0;

    char *cl = strstr(buffer, "Content-Length:");

    if (cl) {
      // cl + strlen("Content-Length:") moves the cl pointer to just after
      // "Content-Length"
      content_length = atoi(cl + strlen("Content-Length:"));
      printf("Content length detected: %d\n", content_length);
    }

    // http headers always end with \r\n\r\n
    char *body_start = strstr(buffer, "\r\n\r\n");
    int bytes_read = strlen(buffer);
    int received_header_len = 0;

    if (body_start) {
      body_start += 4; // skip the "\r\n\r\n";
      received_header_len = body_start - buffer;
    }

    int body_bytes_recieved = bytes_read - received_header_len;
    int body_bytes_needed = content_length - body_bytes_recieved;

    while (body_bytes_needed > 0) {
      printf("got here\n");
      int r =
          read(client_fd, buffer + bytes_read, sizeof(buffer) - bytes_read - 1);

      if (r <= 0)
        break;

      bytes_read += r;
      body_bytes_needed -= r;
    }
    buffer[bytes_read] = '\0';

    printf("Received request:\n%s\n", buffer);

    char *body = strstr(buffer, "\r\n\r\n");

    if (body) {
      body += 4;
      printf("BODY: %s\n", body);
    }

    const char *message = "Hello from C!";
    int message_len = strlen(message);
    char header[256];
    int response_header_len = snprintf(header, sizeof(header),
                              "HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/plain\r\n"
                              "Access-Control-Allow-Origin: *\r\n"
                              "Content-Length: %d\r\n"
                              "\r\n",
                              message_len);

    write(client_fd, header, response_header_len);
    write(client_fd, message, message_len);
    close(client_fd);
  }

  close(server_fd);
  return 0;
}