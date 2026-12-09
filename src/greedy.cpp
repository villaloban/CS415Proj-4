#include "greedy.h"

Result greedySort(const KnapsackInstance &instance)
{
    int n = instance.numItems();
    Result result{};

    std::vector<double> ratio(n + 1);
    std::vector<int> order(n);
    for (int i = 1; i <= n; i++)
    {
        ratio[i] = static_cast<double>(instance.values[i - 1]) / instance.weights[i - 1];
        order[i - 1] = i;
        result.basicOps++;
    }
    Sorting sorter;
    sorter.mergeSort(order, ratio, result.basicOps);

    int remainingCapacity = instance.capacity;
    std::vector<bool> selected(n + 1, false);

    for (int idx = 0; idx < n; ++idx)
    {
        int item = order[idx];
        int weight = instance.weights[item - 1];
        result.basicOps++;
        if (weight > remainingCapacity)
        {
            break;
        }
        selected[item] = true;
        result.value += instance.values[item - 1];
        remainingCapacity -= weight;
    }
    for (int i = 1; i <= n; ++i)
    {
        ++result.basicOps;
        if (selected[i])
        {
            result.subset.push_back(i);
        }
    }
    return result;
}

Result greedyHeap(const KnapsackInstance &instance)
{
    int n = instance.numItems();
    Result result{};

    std::vector<HeapNode> heap(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        heap[i].number = i;
        heap[i].value = instance.values[i - 1];
        heap[i].weight = instance.weights[i - 1];
    }
    int size = n;
    MaxHeap maxHeap;
    maxHeap.heapBottomUp(heap, size, result.basicOps);

    int remainingCapacity = instance.capacity;
    std::vector<bool> selected(n + 1, false);

    while (size > 0)
    {
        int item = maxHeap.deleteMax(heap, size, result.basicOps);
        int weight = instance.weights[item - 1];
        result.basicOps++;
        if (weight > remainingCapacity)
        {
            break;
        }
        selected[item] = true;
        result.value += instance.values[item - 1];
        remainingCapacity -= weight;
    }
    for (int i = 1; i <= n; ++i)
    {
        ++result.basicOps;
        if (selected[i])
        {
            result.subset.push_back(i);
        }
    }
    return result;
}