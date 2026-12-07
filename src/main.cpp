#include <chrono>
#include <fstream>
#include <iomanip>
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
    WordCounter counter;
    WordStat stat;
    bool loaded = false;

    std::cout << "英文文本词频统计\n";
    std::cout << "================\n";

    int choice = -1;
    while (choice != 0)
    {
        std::cout << '\n';
        std::cout << "1 读入文本文件\n";
        std::cout << "2 输出全部词频到 result.txt\n";
        std::cout << "3 按频次输出前 N 个词\n";
        std::cout << "4 查一个词出现了几次\n";
        std::cout << "5 按字母顺序输出前 N 个词\n";
        std::cout << "0 退出\n";
        std::cout << "请选择: ";
        std::cin >> choice;

        if (choice == 0)
        {
            break;
        }

        if (choice == 1)
        {
            std::cout << "文件名: ";
            std::string fileName;
            std::cin >> fileName;

            if (!reader.open(fileName))
            {
                std::cout << "打不开 " << fileName << '\n';
                continue;
            }

            counter.clear();
            stat.clear();

            std::vector<std::string> words;
            std::string line;
            while (reader.readLine(line))
            {
                words.clear();
                reader.splitLine(line, words);
                if (words.empty())
                {
                    reader.addSkippedLine();
                    continue;
                }
                for (std::size_t i = 0; i < words.size(); i++)
                {
                    std::string w = TextReader::filterWord(words[i]);
                    if (!w.empty())
                    {
                        counter.insert(w);
                    }
                }
                reader.addWordCount((int)words.size());
            }
            reader.close();

            stat.load(counter);
            loaded = true;

            Sorter::resetCompareCount();
            std::vector<WordItem> temp = stat.getItems();
            Sorter::sortByFreq(temp);
            stat.editableItems() = temp;

            std::cout << "读完了，共 " << stat.size() << " 个不同的词\n";
        }
        else if (choice == 2)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            std::ofstream out("result.txt");
            if (!out.is_open())
            {
                std::cout << "写文件失败\n";
                continue;
            }
            out << "word\tcount\n";
            for (int i = 0; i < stat.size(); i++)
            {
                out << stat[i].word << '\t' << stat[i].count << '\n';
            }
            out.close();
            std::cout << "已经写到 result.txt\n";
        }
        else if (choice == 3)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            int n = 10;
            std::cout << "要看前几个: ";
            std::cin >> n;
            if (n > stat.size())
            {
                n = stat.size();
            }
            std::cout << "序号  单词                次数\n";
            std::cout << "--------------------------------\n";
            for (int i = 0; i < n; i++)
            {
                std::cout << std::setw(3) << i + 1 << "   ";
                std::cout << std::left << std::setw(18) << stat[i].word;
                std::cout << std::right << std::setw(6) << stat[i].count << '\n';
            }
        }
        else if (choice == 4)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            std::cout << "要查的词: ";
            std::string word;
            std::cin >> word;
            std::cout << word << " 出现了 " << stat[word] << " 次\n";
        }
        else if (choice == 5)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            int n = 10;
            std::cout << "要看前几个: ";
            std::cin >> n;

            std::vector<WordItem> temp = stat.getItems();
            Sorter::sortByWord(temp);
            if (n > (int)temp.size())
            {
                n = (int)temp.size();
            }
            std::cout << "序号  单词                次数\n";
            std::cout << "--------------------------------\n";
            for (int i = 0; i < n; i++)
            {
                std::cout << std::setw(3) << i + 1 << "   ";
                std::cout << std::left << std::setw(18) << temp[i].word;
                std::cout << std::right << std::setw(6) << temp[i].count << '\n';
            }
        }
        else
        {
            std::cout << "没有这个选项\n";
        }
    }

    std::cout << "再见\n";
    return 0;
}
