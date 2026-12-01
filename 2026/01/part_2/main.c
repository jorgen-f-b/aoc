#include <stdio.h>
#include "../../base.h"
#include "../../read_file.c"
#include "../../d_array.h"
#include "../../parse.c"

typedef struct {
    uint id;
    uint size;
} ID;

#define IDFMT "id: %d, size: %d"
#define IDARGS(I) (I).id, (I).size

Dyn_Array_Make(IDs, ID);

int main(int argc, char **argv) {
    char *filepath = argv[argc-1];
    String file = read_entire_file(filepath);

    IDs ids = {0};

    File_Line_Iter iter = file_line_iter_lit(file);
    while (iter_line(&iter)) {
        char *line = str_cpy_to_cstring(iter.line);
        uint num = parse_uint(line);

        bool found = false;
        foreach(ids, id, {
            if (num == id.id) {
                ids.data[id_i].size++;
                found = true;
                break;
            }
        });
        if (!found) {
            ID id = { num, 1 };
            da_append(&ids, id);
        }
        free(line);
    }
    str_free(&file);

    ID first = {0, INT_MAX};
    ID second = {0, INT_MAX};
    ID third = {0, INT_MAX};
    foreach(ids, id, {
        if (id.size < first.size) {
            third = second;
            second = first;
            first = id;
        } else if (id.size < second.size) {
            third = second;
            second = id;
        } else if (id.size < third.size) {
            third = id;
        }
    });

    printf(IDFMT"\n", IDARGS(first));
    printf(IDFMT"\n", IDARGS(second));
    printf(IDFMT"\n", IDARGS(third));

    printf("Answer: %d\n", first.id * second.id * third.id);

    return 0;
}
