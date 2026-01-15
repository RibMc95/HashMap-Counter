// Hash Map Word Frequency Counter

#include "ProtoHashMap.h"
#include "HashMap.h" // unordered_map-based UMHashMap
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
#include <chrono>
using namespace std;

int main(int argc, char *argv[])
{
    // Read and normalize all tokens once
    auto t_read_start = std::chrono::steady_clock::now();
    ifstream inputFile("input.txt");
    if (!inputFile)
    {
        cout << "Error opening file." << endl;
        return 1;
    }

    vector<string> tokens;
    tokens.reserve(10000);
    string word;
    while (inputFile >> word) // Read word by word
    {
        for (char &ch : word)
        {
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch))); // Normalize to lowercase
        }
        string cleaned;
        cleaned.reserve(word.size());
        for (unsigned char ch : word)
            if (std::isalnum(ch))
            {
                cleaned.push_back(static_cast<char>(ch)); // Keep alphanumeric characters only
            }

        if (!cleaned.empty())
        {
            tokens.push_back(cleaned);
        }
    }
    inputFile.close();
    auto t_read_end = std::chrono::steady_clock::now();
    auto t_read = std::chrono::duration_cast<std::chrono::microseconds>(t_read_end - t_read_start).count();

    // Args: k (top-k), runs
    size_t k = tokens.size();
    long runs = 1;
    if (argc > 1) // Parse k
    {
        try
        {
            long v = std::stol(argv[1]);
            if (v > 0)
            {
                k = static_cast<size_t>(v);
            }
        }
        catch (...)
        {
        }
    }
    if (argc > 2) // Parse runs
    {
        try
        {
            long v = std::stol(argv[2]);
            if (v > 0)
                runs = v;
        }
        catch (...)
        {
        }
    }

    using clock = std::chrono::steady_clock;
    std::chrono::nanoseconds protoTotal{0}, umTotal{0};
    vector<WordFreq> protoTop, umTop;

    for (long i = 0; i < runs; ++i) // Multiple runs for averaging
    {
        // ProtoHashMap path
        auto t0 = clock::now();
        {
            HashMap hm;
            for (const auto &t : tokens) // Add words to ProtoHashMap
            {
                hm.addWord(t);
            }
            vector<WordFreq> freqs;
            hm.getAllWordFrequencies(freqs);
            std::sort(freqs.begin(), freqs.end(), [](const WordFreq &a, const WordFreq &b)
                      { return a.frequency > b.frequency; });
            size_t kk = std::min(k, freqs.size());
            protoTop.assign(freqs.begin(), freqs.begin() + kk);
        }
        auto t1 = clock::now();
        protoTotal += std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0);

        // UMHashMap path
        t0 = clock::now(); // Start timing
        {
            UMHashMap hm2;
            for (const auto &t : tokens) // Add words to UMHashMap
            {
                hm2.addWord(t);
            }
            vector<WordFreq> freqs;
            freqs.reserve(hm2.data().size());
            for (const auto &p : hm2.data()) // Extract word frequencies
            {
                freqs.push_back(WordFreq{p.first, p.second});
            }
            std::sort(freqs.begin(), freqs.end(), [](const WordFreq &a, const WordFreq &b)
                      { return a.frequency > b.frequency; });
            size_t kk = std::min(k, freqs.size());
            umTop.assign(freqs.begin(), freqs.begin() + kk);
        }
        t1 = clock::now();
        umTotal += std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0);
    }

    // Write outputs
    {
        ofstream out("output.txt");
        out << "Top " << protoTop.size() << " word(s) by frequency:" << '\n';
        for (const auto &wf : protoTop)
        {
            out << wf.word << " : " << wf.frequency << '\n';
        }
    }
    {
        ofstream out2("output2.txt");
        out2 << "Top " << umTop.size() << " word(s) by frequency:" << '\n';
        for (const auto &wf : umTop)
        {
            out2 << wf.word << " : " << wf.frequency << '\n';
        }
    }

    // Print average times and profiling
    cout << "Tokenization/cleaning time (ms): " << (t_read / 1000.0) << '\n';
    cout << "ProtoHashMap avg time (ms): " << (protoTotal.count() / 1e6) / runs << '\n';
    cout << "UMHashMap    avg time (ms): " << (umTotal.count() / 1e6) / runs << '\n';

    return 0;
}
