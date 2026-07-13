#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "config.h"
#include "string.h"

#define update(text) system("xsetroot -name \"      "text"\"")
#define white(text) "^c#D9E0EE^"text"^c#1E1D2D^"

char* time_block() {
    const time_t t = time(NULL);
    return ctime(&t);
}

char* cpu_block() {
    static char buf[6];
    int fd = open("/proc/loadavg", O_RDONLY);

    ssize_t status = read(fd, buf, 5);
    close(status);
    if (status < 0) {
        perror("ERROR: read from /proc/loadavg");
        return NULL;
    }
    
    return &buf[0];
}

int main(void) {
    string_buf sb = {0};

    while (1) {
        for (size_t i = 0; i < BLOCKS_COUNT; ++i) {    
            append(&sb, blocks[i]()); 
        }

        char* str = to_cstring(&sb);
        system(str);
        free(str);

        clean(&sb);
        sleep(1);
    }
    
    return 0;
}
