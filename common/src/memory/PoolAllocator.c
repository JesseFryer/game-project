#include <common/memory/PoolAllocator.h>

#include <stdio.h>

PoolAllocator* pool_create(size_t dataTypeSizeBytes, size_t capacity)
{
    const size_t blockSize = sizeof(PoolBlockHeader) + dataTypeSizeBytes;

    PoolAllocator* allocator = malloc(sizeof(PoolAllocator) + (blockSize * capacity));

    // Connect free list. 
    allocator->head = (void*) (allocator + 1);
    char* currBlock = (char*) allocator->head;
    size_t blocksInitialised = 0u;
    while (blocksInitialised < capacity)
    {
        const bool isLastBlock = ++blocksInitialised == capacity;

        PoolBlockHeader* nextBlock = isLastBlock ?
            nullptr :
            (PoolBlockHeader*) (currBlock + blockSize);
        ((PoolBlockHeader*) currBlock)->next = nextBlock;
#if defined (_DEBUG)
        ((PoolBlockHeader*) currBlock)->isFree = true;
#endif // _DEBUG

        currBlock = (char*) nextBlock;
    }

    return allocator;
}

void pool_destroy(PoolAllocator* poolAllocator)
{
    free(poolAllocator);
}

void* pool_alloc(PoolAllocator* poolAllocator)
{
    void* nextFreeBlock = poolAllocator->head;

    if (!nextFreeBlock)
    {
        fprintf(stderr, "pool_alloc failed: "
                        "Capacity reached! "
                        "Please consider increasing capacity.\n");
        return nullptr;
    }

    poolAllocator->head = (void*) ((PoolBlockHeader*) nextFreeBlock)->next;
    ((PoolBlockHeader*) nextFreeBlock)->next = nullptr;
#if defined (_DEBUG)
    ((PoolBlockHeader*) nextFreeBlock)->isFree = false;
#endif // _DEBUG

    return (void*) ((char*) nextFreeBlock + sizeof(PoolBlockHeader));
}

void pool_free(PoolAllocator* poolAllocator, void* data)
{
    void* prevHead = poolAllocator->head;
    void* newHead = (void*) ((char*) data - sizeof(PoolBlockHeader));
    ((PoolBlockHeader*) newHead)->next = prevHead;
#if defined (_DEBUG)
    ((PoolBlockHeader*) newHead)->isFree = true;
#endif // _DEBUG
    poolAllocator->head = newHead;
}

#if defined (_DEBUG)
void dbg_pool_print(PoolAllocator* poolAllocator, const char* dataTypeName, size_t dataTypeSizeBytes, size_t capacity, void(*dataPrinter)(void*))
{
    printf("PoolAllocator: %s\n", dataTypeName);

    // Print head
    printf("[%p, ", (void*) poolAllocator);
    if (poolAllocator->head)
    {
        printf("head = %p]\n", poolAllocator->head);
    }
    else
    {
        printf("head = nullptr]\n");
    }

    size_t blocksPrinted = 0;
    char* curr = (char*) poolAllocator + sizeof(PoolAllocator);
    while (blocksPrinted < capacity)
    {
        PoolBlockHeader* block = ((PoolBlockHeader*) curr);

        // Print header
        if (block->next)
        {
            printf("[%p, next = %p, ", (void*) block, block->next);
        }
        else
        {
            printf("[%p, next = nullptr, ", (void*) block);
        }

        // Print data
        if (block->isFree)
        {
            printf("FREE");
        }
        else if (dataPrinter)
        {
            dataPrinter((char*) block + sizeof(PoolBlockHeader));
        }
        else
        {
            printf("DATA DISPLAY NOT IMPLEMENTED");
        }
        printf("]\n");

        curr += sizeof(PoolBlockHeader) + dataTypeSizeBytes;
        blocksPrinted++;
    }
}
#endif // _DEBUG
