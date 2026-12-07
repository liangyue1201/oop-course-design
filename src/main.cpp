#include <iostream>
#include <string>
#include <vector>

#include "Sorter.h"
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
    Sorter::sortByFreq(stat.editableItems());

    std::cout << "总词数 " << counter.totalWords() << "，不同的词 "
              << stat.size() << " 个\n";

    WordStat top;
    for (int i = 0; i < 10 && i < stat.size(); i++)
    {
        top.editableItems().push_back(stat[i]);
    }
    std::cout << top;

    return 0;
}
