#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int write_message(int fd, const char *message, size_t length){
    size_t offset = 0;
    ssize_t written;

    while (offset < length) {
        written = write(fd, message + offset, length - offset);
        if (written == -1) {
            perror("write");
            return EXIT_FAILURE;
        }
        if (written == 0) {
            fprintf(stderr, "write: no bytes written\n");
            return EXIT_FAILURE;
        }
        offset += (size_t)written;
    }

    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]){
    int fd;
    int status;
    struct sockaddr_un addr;
    const char message[] = "hello from client\n";

    if (argc != 2) {
        fprintf(stderr, "Not enough arguments\n");
        return EXIT_FAILURE;
    }
    if (strlen(argv[1]) >= sizeof(addr.sun_path)) {
        fprintf(stderr, "Socket path is too long\n");
        return EXIT_FAILURE;
    }

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal");
        return EXIT_FAILURE;
    }

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, argv[1]);

    fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        status = EXIT_FAILURE;
    } else {
        status = write_message(fd, message, sizeof(message) - 1);
    }

    if (close(fd) == -1) {
        perror("close");
        status = EXIT_FAILURE;
    }
    return status;
}
