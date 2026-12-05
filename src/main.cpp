#include <iostream>
#include <string>
#include <vector>

#include "TextReader.h"
#include "WordCounter.h"
#include "WordStat.h"

int main()
{
    TextReader reader;
    if (!reader.open("letter.txt"))
    {
        std::cout << "打不开 letter.txt\n";
        return 1;
    }

    WordCounter counter;
    std::string line;

    while (reader.readLine(line))
    {
        std::vector<std::string> temp;
        reader.splitLine(line, temp);
        for (std::size_t i = 0; i < temp.size(); i++)
        {
            std::string w = TextReader::filterWord(temp[i]);
            if (!w.empty())
            {
                counter.insert(w);
            }
        }
    }
    reader.close();

    WordStat stat(counter);

    std::cout << "总词数 " << counter.totalWords() << "，不同的词 "
              << stat.size() << " 个\n";

    std::vector<WordItem>& items = stat.editableItems();
    for (std::size_t i = 0; i + 1 < items.size(); i++)
    {
        for (std::size_t j = 0; j + 1 < items.size() - i; j++)
        {
            if (items[j].count < items[j + 1].count)
            {
                WordItem t = items[j];
                items[j] = items[j + 1];
                items[j + 1] = t;
            }
        }
    }

    std::cout << "前 10 个：\n";
    for (std::size_t i = 0; i < items.size() && i < 10; i++)
    {
        std::cout << items[i].word << ' ' << items[i].count << '\n';
    }

    std::cout << '\n';
    std::string word;
    while (true)
    {
        std::cout << "查个词，输 q 结束: ";
        std::cin >> word;
        if (word == "q")
        {
            break;
        }
        std::cout << word << " 出现了 " << stat[word] << " 次\n";
    }

    return 0;
}
