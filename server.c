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

    read(client_fd, buffer, sizeof(buffer) - 1);

    printf("Received request:\n%s\n", buffer);

    const char *body = "Hello from C!";
    int body_len = strlen(body);
    char header[256];
    int header_len = snprintf(header, sizeof(header),
                              "HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/plain\r\n"
                              "Content-Length: %d\r\n"
                              "\r\n",
                              body_len);

    write(client_fd, header, header_len);
    write(client_fd, body, body_len);
    close(client_fd);
  }

  close(server_fd);
  return 0;
}