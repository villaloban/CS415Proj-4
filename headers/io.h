#ifndef IO_H
#define IO_H

#include <string>
#include "knapsack_types.h"

std::string filePrefix(int caseId);

KnapsackInstance readInstance(int caseId, const std::string &dataDir);

void printHeader(int caseId, const KnapsackInstance &instance);

void printResult(const std::string &label, const Result &result);

#endif // IO_H
