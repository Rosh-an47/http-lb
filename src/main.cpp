#include<cstdio>
#include<cstdlib>
#include<cerrno>
#include<cstring>

static void die(const char* what){
    fprintf(stderr, "fatal: %s: %s\n", what, strerror(errno));
    exit(1);
}

int main(){
    printf("http-lb starting\n");
    return 0;
}