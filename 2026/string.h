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

#define str_foreach_char(S, C, B) for (size_t C##_i = 0; C##_i < (S).size; C##_i++) { \
    char C = (S).data[C##_i]; \
    B; \
}

#ifndef get
#define get(A, I) (A).data[I]
#endif // get

#ifndef set
#define set(A, I, ITEM) (A).data[I] = ITEM
#endif // set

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

bool str_equals_str_str(String s1, String s2) {
    if (s1.size != s2.size) return false;

    for (size_t i = 0; i < s1.size; i++) {
        if (s1.data[i] != s2.data[i]) return false;
    }

    return true;
}

bool str_equals_str_cstr(String s1, const char *s2) {
    size_t s2_size = strlen(s2);
    if (s1.size != s2_size) return false;

    for (size_t i = 0; i < s1.size; i++) {
        if (s1.data[i] != s2[i]) return false;
    }

    return true;
}

#define str_equals(s1, s2) _Generic((s2), \
    String: str_equals_str_str, \
    char *: str_equals_str_cstr \
)(s1, s2)

String str_strip_left_char(String s, char c) {
    size_t start = 0;
    while (s.data[start] == c) start++;
    return str_view(s, start, s.size - start);
}

String str_strip_right_char(String s, char c) {
    size_t size = s.size - 1;
    while (s.data[size] == c) size--;
    return str_view(s, 0, size + 1);
}

String str_strip_char(String s, char c) {
    String stripped_left = str_strip_left_char(s, c);
    return str_strip_right_char(stripped_left, c);
}

#endif // STRING_H
