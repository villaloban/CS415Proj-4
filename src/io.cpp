#include "io.h"
#include <iostream>
#include <fstream>

std::string filePrefix(int caseid)
{
    if (caseid < 0)
    {
        return "invalid";
    }
    return "case_" + std::to_string(caseid);
}

std::vector<int> readInts(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
    }
    std::vector<int> result;
    int value;
    while (file >> value)
    {
        result.push_back(value);
    }

    file.close();
    return result;
}

KnapsackInstance readInstance(int caseId, const std::string &dataDir)
{
    std::string base = dataDir + "/" + filePrefix(caseId);
    KnapsackInstance instance;
    std::vector<int> capacity = readInts(base + "_c.txt");
    if (capacity.empty())
    {
        std::cerr << "Empty capacity file: " << base + "_c.txt" << std::endl;
        return instance;
    }
    instance.capacity = capacity[0];
    instance.weights = readInts(base + "_w.txt");
    instance.values = readInts(base + "_v.txt");
    if (instance.weights.size() != instance.values.size())
    {
        std::cerr << "Weight and value counts differ for " << caseId << std::endl;
        return KnapsackInstance();
    }
    return instance;
}

void printHeader(int caseId, const KnapsackInstance &instance)
{
    std::string filename = filePrefix(caseId);

    std::cout << "File containing the capacity, weights, and values are: "
              << filename << "_c.txt, " << filename << "_w.txt, " << filename << "_v.txt" << std::endl
              << "knapsack capacity: " << instance.capacity << ". Total number of items: " << instance.weights.size() << std::endl;
}

void printResult(const std::string &label, const Result &result)
{
    std::cout << label << " optimal value: " << result.value << std::endl;
    std::cout << label << " optimal subset: ";
    for (size_t i = 0; i < result.subset.size(); ++i)
    {
        std::cout << result.subset[i];
        if (i < result.subset.size() - 1)
        {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
    std::cout << label << " Total Basic Ops: " << result.basicOps << std::endl;
    if (result.space != -1)
    {
        std::cout << label << " Space Taken: " << result.space << std::endl;
    }
}