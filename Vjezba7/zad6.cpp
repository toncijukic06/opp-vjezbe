#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct WordCount
{
    std::string word;
    int count;
};

std::string clean(const std::string& word)
{
    std::string result;
    for (unsigned char c : word) {
        if (std::isalpha(c))
            result += static_cast<char>(std::tolower(c));
    }
    return result;
}

int main()
{
    std::ifstream in("tekst.txt");
    if (!in) {
        std::cout << "Datoteka tekst.txt ne postoji\n";
        return 1;
    }

    std::map<std::string, int> freq;
    std::string word;
    while (in >> word) {
        std::string w = clean(word);
        if (!w.empty())
            ++freq[w];
    }

    std::vector<WordCount> words;
    for (const auto& pair : freq)
        words.push_back({pair.first, pair.second});

    std::sort(words.begin(), words.end(), [](const WordCount& a, const WordCount& b) {
        if (a.count != b.count)
            return a.count > b.count;
        return a.word < b.word;
    });

    std::cout << "razlicitih rijeci: " << freq.size() << '\n';
    std::cout << "alice: " << freq["alice"] << '\n';

    for (std::size_t i = 0; i < 5 && i < words.size(); ++i)
        std::cout << words[i].word << ": " << words[i].count << '\n';

    return 0;
}
