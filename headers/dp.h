#ifndef DP_H
#define DP_H

#include "knapsack_types.h"

// Task 1a: bottom-up DP, fills the whole (n x W) table.
Result knapsackTraditional(const KnapsackInstance &instance);

// Task 1b: top-down memory-function DP, fills only the cells it needs.
Result knapsackMemoryFunction(const KnapsackInstance &instance);

#endif // DP_H