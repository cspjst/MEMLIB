/**
 *  @author      Jeremy Simon Thornton
 *  @copyright   2026 Jeremy Simon Thornton
 */
#include "test_arena.h"

#include <stdio.h>
#include <assert.h>

#include "../MEM/mem_arena.h"
#include "../include/DOS/dos_memory_constants.h"
#include "../include/DOS/dos_memory_services.h"
#include "../include/DOS/dos_version.h"

void test_new() {
    printf("Testing arena new & free...\n");
    dos_memsize_t pcap =64;
    dos_memsize_t bcap = pcap * DOS_PARAGRAPH_SIZE;
    unsigned short maxfree;
    dos_get_free_memory_paragraphs(&maxfree);


    mem_arena_t* arena = mem_new_arena(pcap);
    assert(arena != NULL);
    assert(mem_arena_capacity(arena) == bcap);
    assert(mem_arena_size(arena) == bcap);

    assert( mem_free_arena(arena) == bcap);
    arena = NULL;                           // freed: never touch it again
    assert(mem_free_arena(arena) == 0);     // freeing NULL is harmless

    arena = mem_new_arena(0);
    assert(arena == NULL);
    assert(mem_arena_capacity(arena) == 0);
    assert(mem_arena_alloc(arena, 1) == NULL);
    assert(mem_free_arena(arena) == 0);

    arena = mem_new_arena(maxfree);
    assert(arena == NULL);
    assert(mem_free_arena(arena) == 0);

    printf("PASS\n");
}

void test_alloc() {
    printf("Testing arena alloc...\n");
    dos_memsize_t pcap =128;
    dos_memsize_t bcap = pcap * DOS_PARAGRAPH_SIZE;

    mem_arena_t* arena = mem_new_arena(pcap);
    assert(arena != NULL);
    dos_memsize_t cap = mem_arena_capacity(arena);
    assert(cap == (bcap));
    assert(mem_arena_size(arena) == mem_arena_capacity(arena));

    void* ptr1 = mem_arena_alloc(arena, 100);
    void* ptr2 = mem_arena_alloc(arena, 256);
    void* ptr3 = mem_arena_alloc(arena, 50);

    assert(ptr1 != NULL);
    assert(ptr2 != NULL);
    assert(ptr3 != NULL);
    assert((char*)ptr2 == (char*)ptr1 + 100);
    assert((char*)ptr3 == (char*)ptr2 + 256);

    assert(mem_arena_alloc(arena, cap + 1) == NULL);    // larger than the whole arena

    void* ptr = mem_arena_alloc(arena, 0);
    assert(ptr == NULL);    // Zero-byte alloc

    assert(mem_free_arena(arena) == bcap);

    arena = mem_new_arena(pcap);
    assert(arena != NULL);
    cap = mem_arena_capacity(arena); // exact capacity allocation
    void* p = mem_arena_alloc(arena, cap);
    assert(p != NULL);
    assert(mem_arena_size(arena) == 0);
    assert(mem_arena_alloc(arena, 1) == NULL); // Next allocation should fail

    assert(mem_free_arena(arena) == bcap);

    printf("PASS\n");
}

void test_exhaustion() {
    printf("Testing arena alloc exhaustion...\n");
    dos_memsize_t pcap =64;
    dos_memsize_t bcap = pcap * DOS_PARAGRAPH_SIZE;

    mem_arena_t* arena = mem_new_arena(pcap);
    assert(arena != NULL);

    dos_memsize_t cap = mem_arena_capacity(arena);
    dos_memsize_t allocated = 0;

    while (1) { // Allocate in small chunks until exhausted
        void* ptr = mem_arena_alloc(arena, 1);
        if (ptr == NULL) break;
        allocated++;
    }

    assert(allocated == cap);
    assert(mem_arena_size(arena) == 0);

    assert(mem_free_arena(arena) == bcap);

    printf("PASS\n");
}

void test_mcb() {
    printf("Testing arena mcb...\n");
    dos_memsize_t pcap =64;
    dos_memsize_t bcap = pcap * DOS_PARAGRAPH_SIZE;

    mem_arena_t* arena = mem_new_arena(pcap);
    assert(arena != NULL);

    const char* mcb = (char*)mem_arena_mcb(arena);
    assert(*mcb == 'M');

    assert(mem_free_arena(arena) == bcap);

    printf("PASS\n");
}

void test_order() {
    printf("Testing pointer ordering...\n");

    mem_arena_t* arena = mem_new_arena(128);
    assert(arena != NULL);

    void* p1 = mem_arena_alloc(arena, 10);
    void* p2 = mem_arena_alloc(arena, 20);
    void* p3 = mem_arena_alloc(arena, 30);

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p3 != NULL);
    assert(p1 < p2);
    assert(p2 < p3);
    assert((char*)p2 == (char*)p1 + 10);
    assert((char*)p3 == (char*)p2 + 20);

    printf("PASS\n");

    mem_free_arena(arena);
}

void test_arena() {
    assert(dos_version() == DOS_VERSION);
    test_new();
    test_alloc();
    test_exhaustion();
    test_mcb();
    test_order();
}
