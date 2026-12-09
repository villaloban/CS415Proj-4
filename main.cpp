#include <iostream>
#include "io.h"
#include "knapsack_types.h"
#include "dp.h"
#include "dp_hash.h"
#include "hash_table.h"
#include "greedy.h"
#include "max_heap.h"
#include "sorting.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <case number>" << std::endl;
        return 1;
    }

    const std::string dataDir = "KnapsackTestData";
    const long long K = 10000000;

    int caseId = std::stoi(argv[1]);
    KnapsackInstance instance = readInstance(caseId, dataDir);
    if (instance.numItems() == 0)
    {
        std::cerr << "Error reading instance for caseId: " << caseId << std::endl;
        return 1;
    }
    printHeader(caseId, instance);
    std::cout << std::endl;
    printResult("(1a) Traditional Dynamic Programming", knapsackTraditional(instance));
    std::cout << std::endl;
    printResult("(1b) Memory-function Dynamic Programming", knapsackMemoryFunction(instance));
    std::cout << std::endl;
    printResult("(1c) Space-efficient Dynamic Programming", knapsackHashTable(instance, K, vanillaHash));
    std::cout << std::endl;
    printResult("(1c) Space-efficient Bit-concatenation Hash", knapsackHashTable(instance, K, bitConcatHash));
    std::cout << std::endl;
    printResult("(2a) Greedy Approach", greedySort(instance));
    std::cout << std::endl;
    printResult("(2b) Heap-based Greedy Approach", greedyHeap(instance));

    return 0;
}