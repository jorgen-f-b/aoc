#include "base.h"
#include "string.h"

#define Parse_Make_S(T) \
T parse_##T(String s_num) { \
    T num = 0; \
    bool is_negative = false; \
    uint i = 0; \
    String s = str_strip_char(s_num, ' '); \
    if (s.data[i] == '-') { \
        is_negative = true; \
        i++; \
    } \
    while (i < s.size) { \
        if (s.data[i] == ' ' || s.data[i] == ',' || s.data[i] == '_') continue; \
        num *= 10; \
        num += s.data[i] - '0'; \
        i++; \
    } \
    if (is_negative) num = -num; \
    return num; \
}

#define Parse_Make_U(T) \
T parse_##T(String s_num) { \
    T num = 0; \
    String s = str_strip_char(s_num, ' '); \
    for (uint i = 0; i < s.size; i++) { \
        if (s.data[i] == ' ' || s.data[i] == ',' || s.data[i] == '_') continue; \
        num *= 10; \
        num += s.data[i] - '0'; \
    } \
    return num; \
}

Parse_Make_S(int)
Parse_Make_U(uint)
Parse_Make_S(i8)
Parse_Make_U(u8)
Parse_Make_S(i16)
Parse_Make_U(u16)
Parse_Make_S(i32)
Parse_Make_U(u32)
Parse_Make_S(i64)
Parse_Make_U(u64)
