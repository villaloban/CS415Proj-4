#include "dp_hash.h"
#include <algorithm>

long long vanillaHash(int i, int j, int n, int w, long long k)
{
    return (static_cast<long long>(i - 1) * w + j) % k;
}

int bitCount(int x)
{
    int b = 0;
    while (x > 0)
    {
        b++;
        x >>= 1;
    }
    return b;
}

long long bitConcatHash(int i, int j, int n, int w, long long k)
{
    int b_n = bitCount(n);
    int b_w = bitCount(w);
    long long r = (1LL << (b_n + b_w)) | (static_cast<long long>(i) << b_w) | j;
    return r % k;
}

long long mfHash(int i, int j, const KnapsackInstance &inst, HashTable &table, long long &basicOps)
{
    if (i == 0 || j == 0)
    {
        return 0;
    }
    long long value;
    if (table.find(i, j, value, basicOps))
    {
        return value;
    }
    basicOps++;
    int weight = inst.weights[i - 1];
    long long valuei = inst.values[i - 1];

    if (j < weight)
    {
        value = mfHash(i - 1, j, inst, table, basicOps);
    }
    else
    {
        long long withoutItem = mfHash(i - 1, j, inst, table, basicOps);
        long long withItem = valuei + mfHash(i - 1, j - weight, inst, table, basicOps);
        value = std::max(withoutItem, withItem);
    }
    table.insert(i, j, value);
    return value;
}

// traceback function to retrieve the optimal subset of items
long long F(int i, int j, const HashTable &table, long long &basicOps)
{
    if (i == 0 || j == 0)
    {
        return 0;
    }
    long long value = 0;
    table.find(i, j, value, basicOps);
    return value;
}

Result knapsackHashTable(const KnapsackInstance &instance,
                         long long k,
                         HashFunction hash)
{
    int n = instance.numItems();
    int w = instance.capacity;
    HashTable table(n, w, k, hash);
    long long basicOps = 0;
    long long optimalValue = mfHash(n, w, instance, table, basicOps);
    std::vector<int> subset;
    int j = w;
    for (int i = n; i >= 1; --i)
    {
        basicOps++;
        if (F(i, j, table, basicOps) != F(i - 1, j, table, basicOps))
        {
            subset.push_back(i);
            j -= instance.weights[i - 1];
        }
    }
    std::reverse(subset.begin(), subset.end());
    Result result;
    result.value = optimalValue;
    result.subset = subset;
    result.basicOps = basicOps;
    result.space = k;
    return result;
}