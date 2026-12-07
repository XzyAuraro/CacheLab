/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int all_resident(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; i++)
        cache_load((uint32_t)i * stride);
    for (int i = 0; i < count; i++) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }
    return 1;
}

void solve(void)
{
    const int ways[] = {1, 2, 3, 4, 5, 6, 8, 12, 16};
    int b = 0;
    int s = 0;
    int E = 0;
    int policy = POLICY_LRU;
    int write_allocate;
    int low, high, mid;
    int seen_hit = 0;
    int seen_miss = 0;
    uint32_t stride;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    stride = 1u << (b + 9);
    low = 0;
    high = (int)(sizeof(ways) / sizeof(ways[0])) - 1;
    while (low < high) {
        mid = low + (high - low) / 2;
        if (all_resident(ways[mid] + 1, stride))
            low = mid + 1;
        else
            high = mid;
    }
    E = ways[low];

    low = 1;
    high = 9;
    while (low < high) {
        mid = low + (high - low) / 2;
        if (all_resident(E + 1, 1u << (b + mid)))
            low = mid + 1;
        else
            high = mid;
    }
    s = low;

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    if (E > 1) {
        stride = 1u << (b + s);
        for (int trial = 0; trial < 1024; trial++) {
            cache_flush();
            for (int i = 0; i < E; i++)
                cache_load((uint32_t)i * stride);
            cache_load(0);
            cache_load((uint32_t)E * stride);
            if (cache_load(0))
                seen_hit = 1;
            else
                seen_miss = 1;
            if (seen_hit && seen_miss)
                break;
        }
        if (seen_hit && seen_miss)
            policy = POLICY_RANDOM;
        else if (seen_miss)
            policy = POLICY_FIFO;
    }

    report(b, s, E, policy, write_allocate);
}
