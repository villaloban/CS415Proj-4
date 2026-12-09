#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <vector>

using HashFunction = long long (*)(int i, int j, int n, int w, long long k);

class HashTable
{

    struct Cell
    {
        int i;
        int j;
        long long value;
        Cell *next;
    };

public:
    HashTable(int numItems, int capacity, long long bucketCount, HashFunction hashFn);
    ~HashTable();
    bool find(int i, int j, long long &value, long long &basicOps) const;
    long long insert(int i, int j, long long value);

    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;

private:
    // Hash table implementation details
    int n;       // number of items
    int w;       // capacity
    long long k; // number of buckets
    HashFunction hashFunction;
    std::vector<Cell *> buckets;
};

#endif // HASH_TABLE_H