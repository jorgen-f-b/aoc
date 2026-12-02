#include <stdio.h>
#include "../../base.h"
#include "../../read_file.c"

int waypoint_get_index(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return -1;
}

int waypoint_map[6][6] = {
    { 6, 1, 2, 3, 4, 5 },
    { 5, 6, 1, 2, 3, 4 },
    { 4, 5, 6, 1, 2, 3 },
    { 3, 4, 5, 6, 1, 2 },
    { 2, 3, 4, 5, 6, 1 },
    { 1, 2, 3, 4, 5, 6 },
};

String waypoints_optimal_order = str("rvbgyo");

int main(int argc, char **argv) {
    String file = read_entire_file(argv[1]);

    File_Line_Iter iter = file_line_iter_lit(file);
    while (iter_line(&iter)) {
        uint index = 0;
        str_foreach_char(waypoints_optimal_order, optimal, {
            for (int i = index; i < iter.line.size; i++) {
                if (iter.line.data[i] == optimal) {
                    iter.line.data[i] = iter.line.data[index];
                    iter.line.data[index] = optimal;
                    index++;
                }
            }
        });

        char current_waypoint = 'r';
        u32 total_distance = 0;
        str_foreach_char(iter.line, waypoint, {
            int index_current = waypoint_get_index(current_waypoint);
            int index_next = waypoint_get_index(waypoint);
            int distance = waypoint_map[index_current][index_next];
            total_distance += distance;
            current_waypoint = waypoint;
        });
        printf("%"PRIu32"\n", total_distance);
    }

    str_free(&file);
    return 0;
}
