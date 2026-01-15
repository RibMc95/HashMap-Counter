#ifndef HASHMAP_H
#define HASHMAP_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct WordFreq
{
    std::string word;
    int frequency;
};

class HashMap
{
private:
    enum class EntryState
    {
        EMPTY,
        OCCUPIED,
        DELETED
    };
    struct Entry
    {
        std::string key;
        int value;
        EntryState state;
        Entry() : key(), value(0), state(EntryState::EMPTY) {}
    };

    size_t tableSize;
    size_t uniqueWords;
    std::vector<Entry> table;
    static constexpr double MAX_LOAD_FACTOR = 0.75;

    // List of prime numbers for table sizes (can be extended)
    static constexpr size_t primeList[12] = {
        53, 97, 193, 389, 769, 1543, 3079, 6151, 12289, 24593, 49157, 98317};

    static inline size_t nextPrime(size_t n)
    {
        for (size_t p : primeList)
        {
            if (p > n)
                return p;
        }
        // Fallback: just double if out of range
        return n * 2 + 1;
    }

    static inline size_t hashFunction(const std::string &key, size_t mod)
    {
        size_t hash = 2166136261u;
        for (char c : key)
            hash = (hash ^ c) * 16777619u;
        return hash % mod;
    }

    inline size_t hashIndex(const std::string &key) const
    {
        return hashFunction(key, tableSize);
    }

    void rehash()
    {
        size_t newSize = nextPrime(tableSize * 2);
        std::vector<Entry> newTable(newSize);
        for (const auto &entry : table)
        {
            if (entry.state == EntryState::OCCUPIED)
            {
                size_t idx = hashFunction(entry.key, newSize);
                while (newTable[idx].state == EntryState::OCCUPIED)
                {
                    idx = (idx + 1) % newSize;
                }
                newTable[idx].key = entry.key;
                newTable[idx].value = entry.value;
                newTable[idx].state = EntryState::OCCUPIED;
            }
        }
        table = std::move(newTable);
        tableSize = newSize;
    }

public:
    explicit HashMap(size_t initialSize = 53)
        : tableSize(nextPrime(initialSize)), uniqueWords(0), table(nextPrime(initialSize)) {}

    ~HashMap() = default;

    inline void addWord(const std::string &word)
    {
        size_t startIdx = hashIndex(word);
        size_t idx = startIdx;
        size_t i = 0;
        while (i < tableSize)
        {
            idx = (startIdx + i * i) % tableSize;
            if (table[idx].state == EntryState::EMPTY || table[idx].state == EntryState::DELETED)
            {
                table[idx].key = word;
                table[idx].value = 1;
                table[idx].state = EntryState::OCCUPIED;
                uniqueWords++;
                if (static_cast<double>(uniqueWords) / tableSize > MAX_LOAD_FACTOR)
                {
                    rehash();
                }
                return;
            }
            else if (table[idx].state == EntryState::OCCUPIED && table[idx].key == word)
            {
                table[idx].value++;
                return;
            }
            ++i;
        }
        // Table full (should not happen with resizing)
    }

    inline int getWordCount(const std::string &word) const
    {
        size_t startIdx = hashFunction(word, tableSize);
        size_t idx = startIdx;
        size_t i = 0;
        while (i < tableSize)
        {
            idx = (startIdx + i * i) % tableSize;
            if (table[idx].state == EntryState::EMPTY)
            {
                return 0;
            }
            else if (table[idx].state == EntryState::OCCUPIED && table[idx].key == word)
            {
                return table[idx].value;
            }
            ++i;
        }
        return 0;
    }

    inline size_t uniqueWordCount() const
    {
        return uniqueWords;
    }

    void getAllWordFrequencies(std::vector<WordFreq> &wordFreqs) const
    {
        for (const auto &entry : table)
        {
            if (entry.state == EntryState::OCCUPIED)
            {
                wordFreqs.push_back({entry.key, entry.value});
            }
        }
    }
};

#endif // HASHMAP_H
