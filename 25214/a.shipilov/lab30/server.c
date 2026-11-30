#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
int print_uppercase(int client_fd){
    char buffer[20];
    ssize_t count;
    size_t i;

    while ((count = read(client_fd, buffer, sizeof(buffer) - 1)) != 0) {
        if (count == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        for (i = 0; i < (size_t)count; ++i)
            buffer[i] = toupper((unsigned char)buffer[i]);

        buffer[count] = '\0';
        if (printf("%s", buffer) < 0) {
            perror("printf");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}

int serve_client(int listen_fd){
    int client_fd;
    int status;

    if (listen(listen_fd, 1) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    client_fd = accept(listen_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    status = print_uppercase(client_fd);
    close(client_fd);
    return status;
}

int main(int argc, char *argv[]){
    int listen_fd;
    int status;
    struct sockaddr_un addr;

    if (argc != 2) {
        fprintf(stderr, "Not enough arguments\n");
        return EXIT_FAILURE;
    }
    if (strlen(argv[1]) >= sizeof(addr.sun_path)) {
        fprintf(stderr, "Socket path is too long\n");
        return EXIT_FAILURE;
    }

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, argv[1]);

    listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    status = serve_client(listen_fd);
    close(listen_fd);
    if (unlink(argv[1]) == -1) {
        perror("unlink");
        status = EXIT_FAILURE;
    }
    return status;
}
