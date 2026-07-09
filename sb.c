#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "config.h"
#include "string.h"

#define update(text) system("xsetroot -name \"      "text"\"")
#define white(text) "^c#D9E0EE^"text"^c#1E1D2D^"

char* time_block() {
    const time_t t = time(NULL);
    return ctime(&t);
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
