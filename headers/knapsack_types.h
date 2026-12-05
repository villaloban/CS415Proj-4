#ifndef KNAPSACK_TYPES_H
#define KNAPSACK_TYPES_H

#include <vector>

struct KnapsackInstance
{
    int capacity = 0;         // W
    std::vector<int> values;  // v1..vn
    std::vector<int> weights; // w1..wn

    int numItems() const { return static_cast<int>(values.size()); }
};

struct Result
{
    long long value = 0;     // optimal / best value found
    std::vector<int> subset; // 1-indexed item numbers, ascending
    long long basicOps = 0;  // value + subset operations combined
    long long space = -1;    // 1c only (e.g. number of buckets k); -1 = not used
};

#endif // KNAPSACK_TYPES_H