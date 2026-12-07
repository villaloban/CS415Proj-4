#ifndef DP_HASH_H
#define DP_HASH_H

#include "knapsack_types.h"
#include "hash_table.h"

using HashFunction = long long (*)(int i, int j, int n, int w, long long k);

long long vanillaHash(int i, int j, int n, int w, long long k);

long long bitConcatHash(int i, int j, int n, int w, long long k);

Result knapsackHashTable(const KnapsackInstance &instance,
                         long long k,
                         HashFunction hash);

#endif // DP_HASH_H