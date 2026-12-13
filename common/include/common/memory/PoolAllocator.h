#pragma once

#include <stdlib.h>

/* Pre-allocates a fixed-sized slab of memory with equal-sized blocks to alloc/free from.
 * 
 * ASSUMPTIONS and CONSTRAINTS:
 * 1. If capacity is reached, nullptr is returned on pool_alloc.
 *    Either increase the capacity or consider a different allocator.
 * 2. You will not try to pool_free ptr where ptr does not belong to slab, or is already free'd.
 *
 *         {--blockSize--}
 * [Pool] [(header)(data)] [(header)(data)] [(header)(data)] ...
 *  |_____||_______________|     
 *  head   next
 */

typedef struct
{
    // First free block in free list.
    void* head;

} PoolAllocator;


typedef struct
{
    // Next free block in free list.
    void* next;

#if defined (_DEBUG)
    // dbg_pool_print needs to know if each block is free or not.
    // Providing a flag saves walking free list and duplicating memory.
    bool isFree;
#endif // _DEBUG

} PoolBlockHeader;

PoolAllocator* pool_create(size_t dataTypeSizeBytes, size_t capacity); 
void           pool_destroy(PoolAllocator* poolAllocator); 

void* pool_alloc(PoolAllocator* poolAllocator);
void  pool_free(PoolAllocator* poolAllocator, void* data);

#if defined (_DEBUG)
/* Debug function to print out PoolAllocator as follows:
 *
 * [PoolAllocator]
 * [block1]
 * [block2]
 * [block3]
 * ...
 * 
 * For exmaple, an "int" allocator of capacity 10 could look like:
 *
 * PoolAllocator: int
 * [0x65333a399010, head = 0x65333a3990b8]
 * [0x65333a399018, next = nullptr, FREE]
 * [0x65333a39902c, next = nullptr, 1]
 * [0x65333a399040, next = 0x65333a399018, FREE]
 * [0x65333a399054, next = nullptr, 3]
 * [0x65333a399068, next = 0x65333a399040, FREE]
 * [0x65333a39907c, next = nullptr, 5]
 * [0x65333a399090, next = 0x65333a399068, FREE]
 * [0x65333a3990a4, next = nullptr, 7]
 * [0x65333a3990b8, next = 0x65333a399090, FREE]
 * [0x65333a3990cc, next = nullptr, 9]
 *
 */
void dbg_pool_print(PoolAllocator* poolAllocator, const char* dataTypeName, size_t dataTypeSizeBytes, size_t capacity, void(*dataPrinter)(void*));
#endif // _DEBUG
