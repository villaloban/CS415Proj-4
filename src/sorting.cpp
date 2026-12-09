#include "sorting.h"

void Sorting::mergeSort(std::vector<int> &arr, const std::vector<double> &ratio, long long &basicOps)
{
    int m = static_cast<int>(arr.size());
    if (m <= 1)
        return;

    int mid = m / 2;
    std::vector<int> B(mid);
    std::vector<int> C(m - mid);

    for (int i = 0; i < mid; ++i)
        B[i] = arr[i];
    for (int i = mid; i < m; ++i)
        C[i - mid] = arr[i];

    mergeSort(B, ratio, basicOps);
    mergeSort(C, ratio, basicOps);
    merge(arr, B, C, ratio, basicOps);
}

void Sorting::merge(std::vector<int> &A, std::vector<int> &B, std::vector<int> &C, const std::vector<double> &ratio, long long &basicOps)
{
    int p = static_cast<int>(B.size());
    int q = static_cast<int>(C.size());
    int i = 0, j = 0, k = 0;
    while (i < p && j < q)
    {
        ++basicOps;
        if (ratio[B[i]] >= ratio[C[j]])
        {
            A[k] = B[i];
            ++i;
        }
        else
        {
            A[k] = C[j];
            ++j;
        }
        ++k;
    }
    while (i < p)
    {
        A[k] = B[i];
        ++i;
        ++k;
    }
    while (j < q)
    {
        A[k] = C[j];
        ++j;
        ++k;
    }
}