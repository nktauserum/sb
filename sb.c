#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "string.h"

char* time_block() {
    const time_t t = time(NULL);
    return ctime(&t);
}

char* cpu_block() {
    static char buf[6];
    int fd = open("/proc/loadavg", O_RDONLY);

    ssize_t status = read(fd, buf, 4);
    close(fd);
    if (status < 0) {
        perror("ERROR: read from /proc/loadavg");
        return NULL;
    }
    
    return &buf[0];
}

char* mem_block() {
    static char buf[32];

    const char* cmd = "free -h | awk '/^Mem/ { print $3 }' | sed 's/i//g'";
    FILE* out = popen(cmd, "r");
    if (!out) return NULL;

    char* str = fgets(buf, sizeof(buf), out);
    pclose(out);
    if (!str) {
        return NULL;
    }

    buf[strcspn(buf, "\n")] = '\0';

    return &buf[0];
}

int main(void) {
    string_buf sb = {0};

    while (1) {
        for (size_t i = 0; i < BLOCKS_COUNT; ++i) {    
            append(&sb, blocks[i]()); 
        }

        char* str = to_cstring(&sb);
        if (!str) {
            printf("to_cstring() failed\n");
            continue;
        }
        system(str);
        free(str);

        clean(&sb);
        sleep(1);
    }
    
    return 0;
}
