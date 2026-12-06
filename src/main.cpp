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
            if (items[j] < items[j + 1])
            {
                WordItem t = items[j];
                items[j] = items[j + 1];
                items[j + 1] = t;
            }
        }
    }

    // 整张表两千多条，直接输出刷屏，先拼一个只有前 10 条的小表试试运算符
    WordStat top;
    for (int i = 0; i < 10 && i < stat.size(); i++)
    {
        top.editableItems().push_back(stat[i]);
    }
    std::cout << top;

    WordStat empty;
    std::cout << "空表比大小: " << (empty < stat) << '\n';

    return 0;
}
