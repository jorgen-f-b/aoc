#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "string.h"

String read_entire_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    fseek(f, 0, SEEK_END);
    int file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(file_size + 1);

    fread(data, file_size, 1, f);
    fclose(f);
    data[file_size] = 0;

    return (String){ file_size, data };
}

typedef struct {
    String file;
    String line;
    size_t file_idx;
} File_Line_Iter;
#define file_line_iter_lit(F) (File_Line_Iter){ F, { 0, "" }, 0 }

bool iter_line(File_Line_Iter *iter) {
    if (iter->file_idx >= iter->file.size) return false;

    size_t start = iter->file_idx;
    while (iter->file.data[iter->file_idx] != '\n') iter->file_idx++;
    iter->line = str_view(iter->file, start, iter->file_idx - start);
    iter->file_idx++;

    return true;
}
