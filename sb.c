#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "config.h"
#include "string.h"
#include "define.h"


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

    const char* cmd = "free -h | awk '/^Mem/ { print $3 }'";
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

char* weather_block() {
    static time_t last_updated;
    static char buf[2048];
    static char out[64];

    time_t time_now = time(NULL);
    if (time_now - last_updated < 15*60) return out;

    FILE* cmd_out = popen(WEATHER_API_CMD, "r");
    if (!cmd_out) return NULL;

    char* str = fgets(buf, sizeof(buf), cmd_out);
    pclose(cmd_out);
    if (!str) {
        return NULL;
    }

    // find the description in json
    const char* desc = "\"description\":";
    char* desc_ptr = strstr(str, desc);
    if (!desc_ptr) return out;
    desc_ptr += strlen(desc);

    char* desc_end = strchr(++desc_ptr, '"');
    size_t desc_len = desc_end - desc_ptr + 1;

    strncpy(out, desc_ptr, --desc_len);
    
    // add separator
    strcpy(out+desc_len, ", ");
    desc_len += 2;


    // find the temperature in json
    const char* temp = "\"temp\":";
    char* temp_ptr = strstr(str, temp);
    if (!temp_ptr) return out;

    temp_ptr += strlen(temp);
    char* temp_end = strchr(temp_ptr, ',');
    size_t temp_len = temp_end - temp_ptr;

    strncpy(out+desc_len, temp_ptr, temp_len);
    out[desc_len+temp_len+1] = '\0';

    last_updated = time_now;

    return out;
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

        int status = system(str);
        if (status != 0) {
            printf("exec cmd: exit %d\n", status);
            continue;
        }
        free(str);

        clean(&sb);
        sleep(1);
    }
    
    return 0;
}
