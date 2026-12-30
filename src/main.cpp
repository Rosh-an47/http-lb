#include<cstdio>
#include<cstdlib>
#include<cerrno>
#include<cstring>
#include<unistd.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<sys/socket.h>

static void die(const char* what){
    fprintf(stderr, "fatal: %s: %s\n", what, strerror(errno));
    exit(1);
}

static int create_listen_socket(uint16_t port){
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if(fd<0) die("socket");

    int one = 1;

    if(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one)) < 0) die("setsockopt");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if(bind(fd, (sockaddr*)&addr, sizeof(addr)) < 0) die("bind");
    if (listen(fd, 128) < 0) die("listen");
    return fd;
}

int main(){
    int listen_fd = create_listen_socket(8080);
    printf("Listening on:%d\n", 8080);
    pause(); //wait forever for now
    close(listen_fd);
    return 0;
}

