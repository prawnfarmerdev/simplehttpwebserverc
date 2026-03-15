#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
 
#define PORT 5050
#define buffer_size 2048
 
int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
 
    struct sockaddr_in addr = { AF_INET, htons(PORT), .sin_addr.s_addr = INADDR_ANY };
    bind(srv, (struct sockaddr *)&addr, sizeof(addr));
    listen(srv, 5);
    printf("Listening on http://localhost:%d\n", PORT);
 
    char buf[buffer_size];
    const char *response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<h1>Ploop ploop im alive!!!</h1>\n";
 
    while (1) {
        int client = accept(srv, NULL, NULL);
        read(client, buf, sizeof(buf));       /* consume the request */
        write(client, response, strlen(response));
        close(client);
    }
}
 
