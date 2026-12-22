#include "../utils.h"
#include "../drawitem.h"

int CS_find_empty_slot(void* pool, int pool_size, CS_Flags active_flag) {
    int idx = -1;
    for (int i = 0; i < pool_size; i++) {
        if (!(pool[i].flags & CS_DRAWITEM_ACTIVE)) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        fputs(".cat (seey.c version)", stderr);
        exit(-1);
    }

    return idx;
}
