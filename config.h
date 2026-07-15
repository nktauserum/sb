#ifndef _CONFIG_H
#define _CONFIG_H

#include <stdlib.h>

#define die(text) do { \
        printf(text); \
        exit(1); \
    } while (0) \

typedef char* (*block_f)();
char* time_block();
char* cpu_block();
char* mem_block();
char* weather_block();

static block_f blocks[] = {
    weather_block,
    mem_block,
    cpu_block,
    time_block, 
};

#define BLOCKS_COUNT sizeof(blocks)/sizeof(blocks[0])

#endif
