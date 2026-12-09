// Collects the numbers for the report graphs. This is NOT part of p3.
//
// Build (from ~/CS415Proj-4):
//   g++ -std=c++17 -Wall -Iheaders -o report report.cpp src/*.cpp
// Run:
//   ./report            -> cases 1..8, k sweep on case 8 (p08)
//   ./report 10 8       -> cases 1..10, k sweep on case 8
//   ./report 7 8 5000   -> same, but the k sweep starts at k = 5000
//
// Writes two CSV files in the current folder:
//   cases.csv   one row per case: n, W, values and basic ops for 1a, 1b, 1c, 2a, 2b
//   hash_k.csv  one row per k:    basic ops for 1c with the vanilla and bit hash

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "io.h"
#include "dp.h"
#include "dp_hash.h"
#include "greedy.h"

// Set to 1 once the greedy functions exist (rename the calls below if needed).
#define HAVE_GREEDY 1

int main(int argc, char *argv[])
{
    const std::string dataDir = "KnapsackTestData";
    const long long defaultK = 1139063; // same k that main.cpp uses
    const long long maxK = 20000000;    // cap: each bucket is an 8-byte pointer

    int lastCase = (argc > 1) ? std::stoi(argv[1]) : 8;
    int kCase = (argc > 2) ? std::stoi(argv[2]) : 8;
    // Smallest k in the sweep. Very small k puts almost every entry in one chain,
    // and each lookup scans the whole chain, so tiny k can take hours on p08.
    long long minK = (argc > 3) ? std::stoll(argv[3]) : 1000;

    // ---- One row per case: graphs for 1a vs 1b, 2a vs 2b, Task 1 vs Task 2 ----
    std::ofstream cases("cases.csv");
    cases << "case,n,W,value_dp,ops_1a,ops_1b,ops_1c,value_2a,ops_2a,value_2b,ops_2b\n";

    for (int c = 1; c <= lastCase; ++c)
    {
        KnapsackInstance inst = readInstance(c, dataDir);
        if (inst.numItems() == 0)
        {
            std::cerr << "Skipping case " << c << "\n";
            continue;
        }

        Result a = knapsackTraditional(inst);
        Result b = knapsackMemoryFunction(inst);
        Result h = knapsackHashTable(inst, defaultK, vanillaHash);

        cases << c << ',' << inst.numItems() << ',' << inst.capacity << ','
              << a.value << ',' << a.basicOps << ',' << b.basicOps << ',' << h.basicOps;
#if HAVE_GREEDY
        Result g1 = greedySort(inst);
        Result g2 = greedyHeap(inst);
        cases << ',' << g1.value << ',' << g1.basicOps << ',' << g2.value << ',' << g2.basicOps;
#else
        cases << ",,,,";
#endif
        cases << '\n';
        std::cout << "case " << c << " done\n";
    }

    // ---- k sweep on one case: graph for 1c (space k vs basic ops, both hashes) ----
    KnapsackInstance inst = readInstance(kCase, dataDir);
    if (inst.numItems() == 0)
    {
        std::cerr << "Could not read case " << kCase << " for the k sweep\n";
        return 1;
    }

    long long nW = static_cast<long long>(inst.numItems()) * inst.capacity;
    long long top = std::min(nW, maxK);

    std::ofstream ks("hash_k.csv");
    ks << "k,nW,ops_vanilla,ops_bit\n";

    std::cout << "k sweep on case " << kCase << " (nW = " << nW << "), k from "
              << minK << " to " << top << std::endl;

    // k grows by about 1.5x each step, from minK up to the cap
    long long lastK = 0;
    for (double kd = static_cast<double>(minK); kd <= static_cast<double>(top); kd *= 1.5)
    {
        long long k = std::llround(kd);
        if (k == lastK)
            continue;
        lastK = k;

        std::cout << "k = " << k << " ..." << std::flush;
        Result v = knapsackHashTable(inst, k, vanillaHash);
        Result bt = knapsackHashTable(inst, k, bitConcatHash);
        ks << k << ',' << nW << ',' << v.basicOps << ',' << bt.basicOps << std::endl;
        std::cout << " done" << std::endl;
    }

    std::cout << "Wrote cases.csv and hash_k.csv\n";
    return 0;
}
