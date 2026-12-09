// Signature task: runs the Task 1/2 algorithms on a grocery recipe file.
//   weight   = recipe cost in cents
//   value    = servings x nutrition score
//   capacity = grocery budget in cents
//
// Compile: g++ -std=c++17 -Wall -Iheaders -o recipes recipe_main.cpp src/*.cpp
// Run:     ./recipes RecipeData/recipes.csv recipe_results.csv
//
// Writes one row per budget ($10, $20, ... $180):
//   budget,ops_1a,ops_1b,ops_1c,ops_2a,ops_2b,value_dp,value_greedy,leftover_dp,leftover_greedy

#include <fstream>
#include <iostream>
#include "knapsack_types.h"
#include "recipe_parser.h"
#include "dp.h"
#include "dp_hash.h"
#include "greedy.h"

int moneySpent(const Result &r, const std::vector<Recipe> &recipes)
{
    int total = 0;
    for (int item : r.subset)
        total += recipes[item - 1].costCents;
    return total;
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        std::cerr << "Usage: " << argv[0] << " <recipes.csv> <output.csv>" << std::endl;
        return 1;
    }
    const long long K = 10000000; // same as main.cpp

    std::vector<Recipe> recipes = parseRecipes(argv[1]);
    std::vector<int> weights, values;
    toKnapsackArrays(recipes, weights, values, false);

    std::ofstream out(argv[2]);
    out << "budget,ops_1a,ops_1b,ops_1c,ops_2a,ops_2b,value_dp,value_greedy,leftover_dp,leftover_greedy\n";

    for (int dollars = 10; dollars <= 180; dollars += 10)
    {
        KnapsackInstance instance;
        instance.capacity = dollars * 100;
        instance.weights = weights;
        instance.values = values;

        Result a = knapsackTraditional(instance);
        Result b = knapsackMemoryFunction(instance);
        Result c = knapsackHashTable(instance, K, vanillaHash);
        Result g1 = greedySort(instance);
        Result g2 = greedyHeap(instance);

        out << dollars << "," << a.basicOps << "," << b.basicOps << "," << c.basicOps << "," << g1.basicOps << ","
            << g2.basicOps << "," << a.value << "," << g2.value << ","
            << instance.capacity - moneySpent(a, recipes) << "," << instance.capacity - moneySpent(g2, recipes) << "\n";
    }
    std::cout << "wrote " << argv[2] << " (" << recipes.size() << " recipes)" << std::endl;
    return 0;
}
