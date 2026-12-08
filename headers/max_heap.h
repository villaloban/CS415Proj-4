#ifndef MAX_HEAP_H
#define MAX_HEAP_H
#include <vector>

struct HeapNode
{
    int number;
    int value;
    int weight;
};
class MaxHeap
{
public:
    void heapBottomUp(std::vector<HeapNode> &heap, int size, long long &basicOps);
    int deleteMax(std::vector<HeapNode> &heap, int &size, long long &basicOps);

private:
    void SiftDown(std::vector<HeapNode> &heap, int k, int size, long long &basicOps);
};

#endif // MAX_HEAP_H