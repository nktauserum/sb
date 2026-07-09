#include <stdlib.h>

#include "config.h"

typedef struct {
    char* data[BLOCKS_COUNT];
    size_t len;
    size_t common_len;
} string_buf;

void append(string_buf*, const char*);
char* to_cstring(string_buf*);
void clean(string_buf*);

