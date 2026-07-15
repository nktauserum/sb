#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "string.h"

// Must be guaranteed that the count of appends <= BLOCKS_COUNT
void append(string_buf* dest, const char* src) {
    if (!src) return;

    // create a copy of the string
    size_t len = strlen(src);
    char* data;
    if (!(data = malloc(len))) {
        die("append: malloc failed");
    }
    strncpy(data, src, len);

    // append to the next
    dest->data[dest->len++] = data;
    dest->common_len += len;
}

// Don't forget to free that string!
char* to_cstring(string_buf* buf) {
    const char* prefix = "xsetroot -name \"        ^c#D9E0EE^";
    size_t prefix_len = strlen(prefix);

    size_t spaces = (buf->len > 0) ? (buf->len - 1)*3 : 0;

    size_t total = prefix_len + buf->common_len + spaces + 1 /* closing quote */ + 1 /* NUL */;
    char* str = calloc(total, 1);
    if (!str) return NULL;

    size_t off = 0;
    memcpy(str + off, prefix, prefix_len);
    off += prefix_len;

    for (size_t i = 0; i < buf->len; ++i) {
        size_t l = strlen(buf->data[i]);
        strncpy(str + off, buf->data[i], --l);
        off += l;

        // add separator
        if (i + 1 < buf->len) {
            str[off++] = ' ';
            str[off++] = '|';
            str[off++] = ' ';
        }
    }

    str[off++] = '"';
    str[off] = '\0';

    return str;
}

void clean(string_buf* buf) {
    for (size_t i = 0; i < buf->len; ++i) {
        free(buf->data[i]);
    }
    buf->len = buf->common_len = 0;
}
