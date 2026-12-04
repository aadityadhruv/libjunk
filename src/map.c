#include "junk/map.h"
#include "stdlib.h"
#include "string.h"
#include <assert.h>
#include <stdio.h>

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME 1099511628211UL


static uint64_t hash_key(const char* key) {
    uint64_t hash = FNV_OFFSET;
    for (const char* p = key; *p; p++) {
        hash ^= (uint64_t)(unsigned char)(*p);
        hash *= FNV_PRIME;
    }
    return hash;
}


int junk_map_init(struct junk_map *m) {
    m->size = 0;
    m->capacity = 16;
    m->entries = calloc(m->capacity, sizeof(struct junk_map_entry));
    return 0;
}

void* junk_map_get(struct junk_map* m, char* key) {
    uint64_t hash = hash_key(key);
    size_t index = (size_t)(hash & (uint64_t)(m->capacity - 1));

    // Loop till we find an empty entry
    while (m->entries[index].key != NULL) {
        if (strcmp(key, m->entries[index].key) == 0) {
            return m->entries[index].val;
        }
        index++;
        if (index >= m->capacity) {
            index = 0;
        }
    }
    return NULL;
}


int _map_insert_noresize(struct junk_map* m, char* key, void* val) {
    uint64_t hash = hash_key(key);
    size_t index = (size_t)(hash & (uint64_t)(m->capacity - 1));

    while (m->entries[index].key != NULL) {
        // Found key, so update
        if (strcmp(key, m->entries[index].key) == 0) {
            m->entries[index].val = val;
            return 0;
        }
        index++;
        if (index >= m->capacity) {
            // At end of entries array, wrap around.
            index = 0;
        }
    }

    // Didn't find key, allocate+copy if needed, then insert it.
    key = strdup(key);
    if (key == NULL) {
        fprintf(stderr, "Could not allocate key for map_insert: malloc\n");
        return -1;
    }
    m->size += 1;
    m->entries[index].key = key;
    m->entries[index].val = val;
    return 0;
}

int junk_map_insert(struct junk_map* m, char* key, void* val) {
    assert(val != NULL);
    // If length will exceed half of current capacity, expand it
    if (m->size >= m->capacity / 2) {
        size_t new_capacity = m->capacity * 2;
        if (new_capacity < m->capacity) {
            fprintf(stderr, "Error map_insert; capacity overflow\n");
            return -1;  // overflow (capacity would be too big)
        }
        struct junk_map_entry* new_entries = calloc(new_capacity, sizeof(struct junk_map_entry));


        // Temporarily set map's size to zero so that the noresize insert correctly
        // resets the size
        size_t tmp = m->size;
        size_t tmp_cap = m->capacity;
        m->size = 0;
        struct junk_map_entry* old = m->entries;
        m->entries = new_entries;
        m->capacity = new_capacity;

        // Iterate entries, move all non-empty ones to new table's entries.
        for (size_t i = 0; i < tmp_cap; i++) {
            struct junk_map_entry entry = old[i];
            if (entry.key != NULL) {
                _map_insert_noresize(m, entry.key, entry.val);
                // Since we are gonna strdup in the noresize, we should free the old pointer
                free(entry.key);
            }
        }
        // Restore old size back
        m->size = tmp;
        // Free old entries array and update this table's details.
        free(old);
    }
    return _map_insert_noresize(m, key, val);
}

int junk_map_length(struct junk_map* m) {
    return m->size;
}


void junk_map_destroy(struct junk_map *m) {
    for (size_t i = 0; i < m->capacity; i++) {
        free((void*)m->entries[i].key);
    }
    free(m->entries);
}
