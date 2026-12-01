#ifndef STRING_H
#define STRING_H

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t size;
    char *data;
} String;
#define str(S) (String){ sizeof(S) - 1, S }
#define str_view(S, B, L) (String){ L, (S).data + B }

#define STRFMT "%.*s"

void str_free(String *s) {
    if (s->data != NULL) {
        free(s->data);
        s->data = NULL;
        s->size = 0;
    }
}

char *str_cpy_to_cstring(String src) {
    char *dest = (char*)malloc(src.size);
    memcpy(dest, src.data, src.size);
    return dest;
}

bool str_equals(String s1, String s2) {
    if (s1.size != s2.size) return false;

    for (size_t i = 0; i < s1.size; i++) {
        if (s1.data[i] != s2.data[i]) return false;
    }

    return true;
}

#endif // STRING_H
