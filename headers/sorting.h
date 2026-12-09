#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include "knapsack_types.h"

class Sorting
{
public:
    void mergeSort(std::vector<int> &arr, const std::vector<double> &ratio, long long &basicOps);

private:
    void merge(std::vector<int> &A, std::vector<int> &B, std::vector<int> &C, const std::vector<double> &ratio, long long &basicOps);
};

#endif // SORTING_H