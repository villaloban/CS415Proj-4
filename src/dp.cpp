#include "dp.h"
#include <algorithm>

Result knapsackTraditional(const KnapsackInstance &instance)
{
    const int n = instance.numItems();
    const int w = instance.capacity;
    std::vector<std::vector<long long>> F(n + 1, std::vector<long long>(w + 1));

    for (int j = 0; j <= w; ++j)
    {
        F[0][j] = 0;
    }

    for (int i = 0; i <= n; ++i)
    {
        F[i][0] = 0;
    }

    Result result{};

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= w; ++j)
        {
            result.basicOps++;
            if (instance.weights[i - 1] <= j)
            {
                F[i][j] = std::max(F[i - 1][j], F[i - 1][j - instance.weights[i - 1]] + instance.values[i - 1]);
            }
            else
            {
                F[i][j] = F[i - 1][j];
            }
        }
    }

    result.value = F[n][w];

    int j = w;
    for (int i = n; i > 0; --i)
    {
        ++result.basicOps;
        if (F[i][j] != F[i - 1][j])
        {
            result.subset.push_back(i);
            j -= instance.weights[i - 1];
        }
    }

    std::reverse(result.subset.begin(), result.subset.end());
    return result;
}

static long long MFKnapsack(int i, int j, const KnapsackInstance &instance, std::vector<std::vector<long long>> &F, long long &basicOps)
{
    if (F[i][j] < 0)
    {
        basicOps++;
        const int weight = instance.weights[i - 1];
        const int itemValue = instance.values[i - 1];
        long long value;
        if (j < weight)
        {
            value = MFKnapsack(i - 1, j, instance, F, basicOps);
        }
        else
        {
            value = std::max(MFKnapsack(i - 1, j, instance, F, basicOps), itemValue + MFKnapsack(i - 1, j - weight, instance, F, basicOps));
        }
        F[i][j] = value;
    }
    return F[i][j];
}

Result knapsackMemoryFunction(const KnapsackInstance &instance)
{
    const int n = instance.numItems();
    const int w = instance.capacity;
    std::vector<std::vector<long long>> F(n + 1, std::vector<long long>(w + 1, -1));

    for (int j = 0; j <= w; ++j)
    {
        F[0][j] = 0;
    }

    for (int i = 0; i <= n; ++i)
    {
        F[i][0] = 0;
    }

    Result result{};
    result.value = MFKnapsack(n, w, instance, F, result.basicOps);

    int j = w;
    for (int i = n; i > 0; --i)
    {
        ++result.basicOps;
        if (F[i][j] != F[i - 1][j])
        {
            result.subset.push_back(i);
            j -= instance.weights[i - 1];
        }
    }

    std::reverse(result.subset.begin(), result.subset.end());
    return result;
}