#include "io.h"
#include <iostream>

std::string filePrefix(int caseid)
{
    if (caseid < 0)
    {
        return "invalid";
    }
    return "case_" + std::to_string(caseid);
}

KnapsackInstance readInstance(int caseId, const std::string &dataDir)
{
}

void printHeader(int caseId, const KnapsackInstance &instance)
{
    std::string filename = filePrefix(caseId);

    std::cout << "File containing the capicity, weights, and values are: "
              << filename << "_c.txt, " << filename << "_w.txt, " << filename << "_v.txt" << std::endl
              << "knapsack capacity: " << instance.capacity << ". Total number of items: " << instance.weights.size() << std::endl;
}

void printResult(const std::string &label, const Result &result)
{
}