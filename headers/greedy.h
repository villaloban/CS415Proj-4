#ifndef GREEDY_H
#define GREEDY_H

#include "knapsack_types.h"
#include "max_heap.h"
#include "sorting.h"
#include <vector>

// Function declarations for greedy algorithms
Result greedySort(const KnapsackInstance &instance);

Result greedyHeap(const KnapsackInstance &instance);

#endif // GREEDY_H