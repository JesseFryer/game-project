#include <common/memory/PoolAllocator.h>

#include <stdio.h>

void print_int(void* data)
{
    printf("%d", *((int*)data));
}

int main()
{
    constexpr int poolSize = 10;
    int* pInts[poolSize];

    PoolAllocator* intPool = pool_create(sizeof(int), poolSize);
    dbg_pool_print(intPool, "int", sizeof(int), poolSize, print_int);

    for (int i = 0; i < poolSize + 10; i++)
    {
        int* pInt = pool_alloc(intPool);
        if (pInt)
        {
            pInts[i] = pInt;
            *pInt = i;
        }
    }
    dbg_pool_print(intPool, "int", sizeof(int), poolSize, print_int);

    for (int i = 0; i < poolSize; i+= 2)
    {
        pool_free(intPool, pInts[i]);
    }
    dbg_pool_print(intPool, "int", sizeof(int), poolSize, print_int);

    for (int i = 0; i < poolSize; i+= 2)
    {
        int* pInt = pool_alloc(intPool);
        if (pInt)
        {
            pInts[i] = pInt;
            *pInt = i;
        }
    }
    dbg_pool_print(intPool, "int", sizeof(int), poolSize, print_int);

    for (int i = 0; i < poolSize; i++)
    {
        pool_free(intPool, pInts[i]);
    }
    dbg_pool_print(intPool, "int", sizeof(int), poolSize, print_int);

    pool_destroy(intPool);

    return 0;
}
