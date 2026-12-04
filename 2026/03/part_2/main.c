#include <stdio.h>
#include "../../read_file.c"
#include "../../d_array.h"

typedef struct {
    char **data;
    int size;
} Map;

void map_init(Map *m, int size) {
    int header_size = size * sizeof(char *);
    int data_size = size * size;
    m->data = malloc(header_size + data_size);
    void *p = m->data + size;
    for (int i = 0; i < size; i++) {
        m->data[i] = p + (i * size);
    }
    m->size = size;
}

void map_add_line(Map *m, int idx, String line) {
    memcpy(m->data[idx], line.data, m->size);
}

void map_print(Map *m) {
    foreach(*m, l, printf(STRFMT"\n", m->size, l));
}

Dyn_Array_Make(Maps, Map);

void maps_free(Maps *maps) {
    foreach(*maps, m, free(m.data));
}

bool fits_in_map(int map_size, int row, int col, int j, int i) {
    return i < map_size - col && i < map_size - row - j;
}

#define is_tree(M, r, c) ((M).data[r][c] == '#')

int map_calc_squares(Map map) {
    int squares = 0;

    for (int row = 0; row < map.size - 1; row++) {
        for (int col = 0; col < map.size - 1; col++) {
            if (!is_tree(map, row, col)) continue;
            for (int j = 0; j <= col; j++) {
                for (int i = 1; fits_in_map(map.size, row, col, j, i); i++) {
                    if (is_tree(map, row + j, col + i) && is_tree(map, row + j + i, col + i - j) && is_tree(map, row + i, col - j)) {
                        squares++;
                    }
                }
            }
        }
    }

    return squares;
}

int main(int argc, char **argv) {
    String file = read_entire_file(argv[1]);

    Maps maps = {0};

    int idx = 0;
    bool run = true;
    File_Line_Iter iter = file_line_iter_lit(file);
    while (iter_line(&iter)) {
        if (str_equals(iter.line, "---part_1---")) {
            run = false;
            continue;
        }
        if (str_equals(iter.line, "---part_2---")) {
            run = true;
            continue;
        }
        if (!run) continue;

        if (iter.line.size == 0) {
            idx = 0;
            continue;
        }
        if (idx == 0) da_append(&maps, (Map){0});

        Map *m = &get(maps, maps.size - 1);
        if (m->data == NULL) {
            map_init(m, iter.line.size);
        }
        map_add_line(m, idx, iter.line);
        idx++;
    }
    str_free(&file);

    foreach(maps, map, {
        int res = map_calc_squares(map);
        printf("squares: %d\n", res);
    });
    maps_free(&maps);

    return 0;
}
