#ifndef HASHMAP_UM_H
#define HASHMAP_UM_H

using namespace std;
#include <string>
#include <unordered_map>

class UMHashMap
{
private:
    unordered_map<string, int> wordCount; // HashMap to store word counts
public:
    // Constructor
    UMHashMap() = default;

    // Method to add a word to the hashmap
    void addWord(const string &word)
    {
        wordCount[word]++;
    }

    // Method to get the count of a specific word
    int getWordCount(const std::string &word) const
    {
        auto it = wordCount.find(word); // Find the word in the map
        if (it != wordCount.end())      // If found, return its count
        {
            return it->second; // Return the count of the word
        }
        return 0;
    }

    // Method to get the total number of unique words
    size_t uniqueWordCount() const
    {
        return wordCount.size();
    }

    // Accessor to iterate over data
    const unordered_map<string, int> &data() const
    {
        return wordCount;
    }
};
#endif // HASHMAP_UM_H