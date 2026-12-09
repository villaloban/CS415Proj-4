#include "hash_table.h"

HashTable::HashTable(int numItems, int capacity, long long bucketCount, HashFunction hashFn) : n(numItems), w(capacity), k(bucketCount), hashFunction(hashFn), buckets(bucketCount, nullptr) {}

HashTable::~HashTable()
{
    for (auto &bucket : buckets)
    {
        while (bucket)
        {
            Cell *temp = bucket;
            bucket = bucket->next;
            delete temp;
        }
    }
}

long long HashTable::insert(int i, int j, long long value)
{
    int index = hashFunction(i, j, n, w, k);
    Cell *newCell = new Cell{i, j, value, buckets[index]};
    buckets[index] = newCell;
    return value;
}

bool HashTable::find(int i, int j, long long &value, long long &basicOps) const
{
    int index = hashFunction(i, j, n, w, k);
    Cell *current = buckets[index];
    while (current)
    {
        basicOps++;
        if (current->i == i && current->j == j)
        {
            value = current->value;
            return true;
        }
        current = current->next;
    }
    return false;
}
