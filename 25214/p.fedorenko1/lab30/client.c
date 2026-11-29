#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(void) {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);

    if (fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", "lab30.sock");

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(fd);
        return 1;
    }

    const char text[] = "Hello, WorLD! Text 123.\n";
    size_t sent = 0;
    size_t length = sizeof(text) - 1;

    while (sent < length) {
        ssize_t n = write(fd, text + sent, length - sent);

        if (n <= 0) {
            if (n == -1) {
                perror("write");
            } else {
                fprintf(stderr, "write returned 0\n");
            }
            close(fd);
            return 1;
        }

        sent += (size_t)n;
    }

    close(fd);
    return 0;
}
