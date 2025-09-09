#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mymemory.h"
#include <stdint.h>

static size_t align_size(size_t size) {
    size_t alignment = sizeof(void*);
    return (size + alignment - 1) & ~(alignment - 1);
}

mymemory_t* mymemory_init(size_t size) {
    mymemory_t *memory = malloc(sizeof(mymemory_t));
    if (!memory) return NULL;

    memory->pool = malloc(size);
    if (!memory->pool) {
        free(memory);
        return NULL;
    }
    memory->total_size = size;
    memory->head = NULL;

    return memory;
}

static void* find_space_first_fit(mymemory_t *memory, size_t size) {
    allocation_t *prev = NULL;
    allocation_t *cur = memory->head;
    char *pool_start = (char*)memory->pool;

    if (!cur) {
        if (memory->total_size >= size)
            return pool_start;
        else
            return NULL;
    }

    if ((char*)cur->start - pool_start >= (ptrdiff_t)size) {
        return pool_start;
    }

    while (cur->next) {
        char *end_cur = (char*)cur->start + cur->size;
        char *start_next = (char*)cur->next->start;

        size_t offset = ((uintptr_t)end_cur) % sizeof(void*);
        if (offset != 0) {
            end_cur += sizeof(void*) - offset;
        }

        if (start_next - end_cur >= (ptrdiff_t)size) {
            return end_cur;
        }
        cur = cur->next;
    }

    char *end_last = (char*)cur->start + cur->size;
    size_t offset = ((uintptr_t)end_last) % sizeof(void*);
    if (offset != 0) {
        end_last += sizeof(void*) - offset;
    }

    if (pool_start + memory->total_size - end_last >= (ptrdiff_t)size) {
        return end_last;
    }

    return NULL;
}

void* mymemory_malloc(mymemory_t *memory, size_t size) {
    if (!memory || size == 0 || size > memory->total_size)
        return NULL;

    size = align_size(size);
    void *addr = find_space_first_fit(memory, size);
    if (!addr) return NULL;

    allocation_t *new_alloc = malloc(sizeof(allocation_t));
    if (!new_alloc) return NULL;

    new_alloc->start = addr;
    new_alloc->size = size;
    new_alloc->next = NULL;

    if (!memory->head) {
        memory->head = new_alloc;
        return addr;
    }

    allocation_t *prev = NULL;
    allocation_t *cur = memory->head;

    while (cur && cur->start < addr) {
        prev = cur;
        cur = cur->next;
    }

    if (prev == NULL) {
        new_alloc->next = memory->head;
        memory->head = new_alloc;
    } else {
        prev->next = new_alloc;
        new_alloc->next = cur;
    }

    return addr;
}

void mymemory_free(mymemory_t *memory, void *ptr) {
    if (!memory || !ptr) return;

    char *pool_start = (char*)memory->pool;
    char *pool_end = pool_start + memory->total_size;
    char *p = (char*)ptr;

    if (p < pool_start || p >= pool_end) return;

    allocation_t *prev = NULL;
    allocation_t *cur = memory->head;

    while (cur) {
        if (cur->start == ptr) {
            if (prev == NULL) {
                memory->head = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void mymemory_display(mymemory_t *memory) {
    if (!memory) return;

    printf("Alocações atuais:\n");
    allocation_t *cur = memory->head;
    if (!cur) {
        printf("  Nenhuma alocação.\n");
        return;
    }

    while (cur) {
        printf("  Início: %p | Tamanho: %zu bytes\n", cur->start, cur->size);
        cur = cur->next;
    }
}

static void find_free_blocks(mymemory_t *memory,
                             size_t *free_count, size_t *max_free_size, size_t *total_free) {
    *free_count = 0;
    *max_free_size = 0;
    *total_free = 0;

    char *pool_start = (char*)memory->pool;
    size_t pool_size = memory->total_size;
    allocation_t *cur = memory->head;

    if (!cur) {
        *free_count = 1;
        *max_free_size = pool_size;
        *total_free = pool_size;
        return;
    }

    size_t gap = (size_t)((char*)cur->start - pool_start);
    if (gap > 0) {
        (*free_count)++;
        *total_free += gap;
        if (gap > *max_free_size) *max_free_size = gap;
    }

    while (cur->next) {
        char *end_cur = (char*)cur->start + cur->size;
        char *start_next = (char*)cur->next->start;
        gap = (size_t)(start_next - end_cur);
        if (gap > 0) {
            (*free_count)++;
            *total_free += gap;
            if (gap > *max_free_size) *max_free_size = gap;
        }
        cur = cur->next;
    }

    char *end_last = (char*)cur->start + cur->size;
    size_t last_gap = (size_t)(pool_start + pool_size - end_last);
    if (last_gap > 0) {
        (*free_count)++;
        *total_free += last_gap;
        if (last_gap > *max_free_size) *max_free_size = last_gap;
    }
}

void mymemory_stats(mymemory_t *memory) {
    if (!memory) return;

    size_t total_allocs = 0;
    size_t total_allocated_bytes = 0;

    allocation_t *cur = memory->head;
    while (cur) {
        total_allocs++;
        total_allocated_bytes += cur->size;
        cur = cur->next;
    }

    size_t total_free_bytes = 0;
    size_t largest_free_block = 0;
    size_t free_fragments = 0;

    find_free_blocks(memory, &free_fragments, &largest_free_block, &total_free_bytes);

    printf("Estatísticas da memória:\n");
    printf("  Número total de alocações: %zu\n", total_allocs);
    printf("  Memória total alocada: %zu bytes\n", total_allocated_bytes);
    printf("  Memória total livre: %zu bytes\n", total_free_bytes);
    printf("  Maior bloco contíguo livre: %zu bytes\n", largest_free_block);
    printf("  Número de fragmentos livres: %zu\n", free_fragments);
}

void mymemory_release(mymemory_t *memory) {
    if (!memory) return;

    allocation_t *cur = memory->head;
    while (cur) {
        allocation_t *next = cur->next;
        free(cur);
        cur = next;
    }

    free(memory->pool);
    free(memory);
}
