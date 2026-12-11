// What C and C++ call of src/malloc/capi.rs and src/global_allocator.
#pragma once

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
#define PURE_MALLOC_NOEXCEPT noexcept
extern "C" {
#else
#define PURE_MALLOC_NOEXCEPT
#endif

#define MIMALLOC_RETURNS_NEW(...) __attribute__((malloc, alloc_size(__VA_ARGS__), warn_unused_result))

#define MI_MAX_ALIGN_SIZE 16

// WebKit has mimalloc's own header, which declares these and more.
#ifndef MIMALLOC_H
#define MIMALLOC_H

void* mi_malloc(size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
void* mi_zalloc(size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
void* mi_calloc(size_t count, size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1, 2);
void* mi_malloc_aligned(size_t size, size_t alignment) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
void* mi_zalloc_aligned(size_t size, size_t alignment) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
void* mi_aligned_alloc(size_t alignment, size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(2);
void* mi_valloc(size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
int mi_posix_memalign(void** result, size_t alignment, size_t size);
void* mi_realloc(void* block, size_t size) MIMALLOC_NOEXCEPT __attribute__((alloc_size(2), warn_unused_result));
void mi_free(void* block) MIMALLOC_NOEXCEPT;
char* mi_strdup(const char* string) MIMALLOC_NOEXCEPT __attribute__((malloc));
char* mi_strndup(const char* string, size_t limit) MIMALLOC_NOEXCEPT __attribute__((malloc));
bool mi_is_in_heap_region(const void* address) MIMALLOC_NOEXCEPT;

void* mi_new(size_t size) MIMALLOC_RETURNS_NEW(1);
void* mi_new_aligned(size_t size, size_t alignment) MIMALLOC_RETURNS_NEW(1);
void* mi_new_nothrow(size_t size) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);
void* mi_new_aligned_nothrow(size_t size, size_t alignment) MIMALLOC_NOEXCEPT MIMALLOC_RETURNS_NEW(1);

void mi_collect(bool force) MIMALLOC_NOEXCEPT;
void mi_process_info(size_t* elapsed_msecs, size_t* user_msecs, size_t* system_msecs, size_t* current_rss, size_t* peak_rss, size_t* current_commit, size_t* peak_commit, size_t* page_faults) MIMALLOC_NOEXCEPT;

typedef enum { mi_option_arena_reserve = 23 } mi_option_t;
void mi_option_set_default(mi_option_t option, long value);

#endif

void mi_on_thread_idle(void) MIMALLOC_NOEXCEPT;
bool mi_on_thread_idle_start(void) MIMALLOC_NOEXCEPT;
void mi_on_thread_idle_end(void) MIMALLOC_NOEXCEPT;
bool mi_os_has_overcommit(void) MIMALLOC_NOEXCEPT;
void mi_let_exclusive_arenas_fail(void) MIMALLOC_NOEXCEPT;

// Each returns a string for mi_free, or null.
char* mi_stats_json(void) MIMALLOC_NOEXCEPT;
char* mi_heap_dump_json(bool with_blocks, bool hide_addresses) MIMALLOC_NOEXCEPT;

#ifdef __cplusplus
}
#endif
