#include "max_heap.h"

void MaxHeap::SiftDown(std::vector<HeapNode> &heap, int k, int size, long long &basicOps)
{
    while (k <= size / 2)
    {
        int j = 2 * k;
        if (j < size)
        {
            basicOps++;
            if (1LL * heap[j].value * heap[j + 1].weight < 1LL * heap[j + 1].value * heap[j].weight)
            {
                j++;
            }
        }
        basicOps++;
        if (1LL * heap[k].value * heap[j].weight >= 1LL * heap[j].value * heap[k].weight)
        {
            break;
        }
        std::swap(heap[k], heap[j]);
        k = j;
    }
}

void MaxHeap::heapBottomUp(std::vector<HeapNode> &heap, int size, long long &basicOps)
{
    for (int i = size / 2; i >= 1; --i)
    {
        SiftDown(heap, i, size, basicOps);
    }
}

int MaxHeap::deleteMax(std::vector<HeapNode> &heap, int &size, long long &basicOps)
{
    int max = heap[1].number;
    heap[1] = heap[size];
    size--;
    if (size > 0)
    {
        SiftDown(heap, 1, size, basicOps);
    }
    return max;
}