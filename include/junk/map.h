#pragma once
#include "stdint.h"
#include <stddef.h>
/*
 * Simple HashMap Implementation
 * Borrowed from https://benhoyt.com/writings/hash-table-in-c/
 * An unordered map of key-value pairs
 *
 */

struct junk_map_entry {
    char* key;
    void* val;
};
/*
 * The main map struct.
 *
 */
struct junk_map {
    size_t capacity;
    size_t size;
    struct junk_map_entry* entries;
};


/* map_init
 */
int junk_map_init(struct junk_map* m);

/*
 * Insert an item in an initialized map at a given position pos
 */
int junk_map_insert(struct junk_map* m, char* key, void* val);

/*
 * Get the current size of a map
 */
int junk_map_length(struct junk_map* m);
/*
 * Get the pointer stored in the map at index from the map m
 */
void* junk_map_get(struct junk_map* m, char* key); 

void junk_map_destroy(struct junk_map* m);
