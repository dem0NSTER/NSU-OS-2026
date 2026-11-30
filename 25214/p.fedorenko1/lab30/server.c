

#include <stdio.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(void) {
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", "lab30.sock");

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 1) == -1) {
        perror("listen");
        close(server_fd);
        unlink(addr.sun_path);
        return 1;
    }

    int client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == -1) {
        perror("accept");
        close(server_fd);
        unlink(addr.sun_path);
        return 1;
    }

    unsigned char buf[BUFSIZ];
    ssize_t r;
    int result = 0;

    while ((r = read(client_fd, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < r; i++) {
            buf[i] = (unsigned char)toupper(buf[i]);
        }

        size_t written = 0;

        while (written < (size_t)r) {
            ssize_t n = write(STDOUT_FILENO, buf + written, (size_t)r - written);

            if (n <= 0) {
                perror("write");
                result = 1;
                break;
            }

            written += (size_t)n;
        }

        if (result != 0) {
            break;
        }
    }

    if (r == -1) {
        perror("read");
        result = 1;
    }

    close(client_fd);
    close(server_fd);
    unlink(addr.sun_path);

    return result;
}
