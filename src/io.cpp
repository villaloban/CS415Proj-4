#include "io.h"
#include <iostream>
#include <fstream>

std::string filePrefix(int caseId)
{
    std::string num = std::to_string(caseId);
    if (caseId < 10)
    {
        num = "0" + num;
    }
    return "p" + num;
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
    std::string prefix = filePrefix(caseId);
    std::string base = dataDir + "/" + prefix;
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
              << filename << "_c.txt, " << filename << "_w.txt, " << filename << "_v.txt" << std::endl;

    std::cout << std::endl;
    std::cout << "Knapsack capacity = " << instance.capacity << ". Total number of items = " << instance.weights.size() << std::endl;
}

void printResult(const std::string &label, const Result &result)
{
    std::cout << label << " Optimal value: " << result.value << std::endl;
    std::cout << label << " Optimal subset: {";
    for (size_t i = 0; i < result.subset.size(); ++i)
    {
        std::cout << result.subset[i];
        if (i < result.subset.size() - 1)
        {
            std::cout << ", ";
        }
    }
    std::cout << "}";
    std::cout << std::endl;
    std::cout << label << " Total Basic Ops: " << result.basicOps << std::endl;
    if (result.space != -1)
    {
        std::cout << label << " Space Taken: " << result.space << std::endl;
    }
}