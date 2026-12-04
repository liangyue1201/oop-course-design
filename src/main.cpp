#include <iostream>
#include <string>
#include <vector>

#include "TextReader.h"
#include "WordCounter.h"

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

    std::cout << "总词数 " << counter.totalWords() << "，不同的词 "
              << counter.size() << " 个\n";

    // 链表里没有下标的说法，先倒进数组再排，反正只是看看结果
    std::vector<WordItem> items;
    for (WordNode* p = counter.head(); p != 0; p = p->next)
    {
        items.push_back(p->item);
    }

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

    return 0;
}
