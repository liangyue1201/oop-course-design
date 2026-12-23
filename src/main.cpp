#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "Sorter.h"
#include "TextReader.h"
#include "WordCounter.h"
#include "WordStat.h"

// 这个程序读一个英文文本，统计每个词出现多少次，
// 然后按频次或者按字母排出来看。

// 输出前 n 个词，n 不传就是 10
void printTopWords(const WordStat& stat, int n = 10)
{
    if (stat.size() == 0)
    {
        std::cout << "一个词都没统计到，没东西可排\n";
        return;
    }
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

// 画柱子，最长的一根固定 50 个字符，别的按比例缩
void drawBarChart(const WordStat& stat, int n = 10)
{
    if (stat.size() == 0)
    {
        std::cout << "一个词都没统计到，画不了柱子\n";
        return;
    }
    if (n > stat.size())
    {
        n = stat.size();
    }

    int maxCount = stat[0].count;
    if (maxCount == 0)
    {
        std::cout << "最高频次是 0，画不了柱子\n";
        return;
    }

    std::cout << "频次分布\n";
    for (int i = 0; i < n; i++)
    {
        int len = stat[i].count * 50 / maxCount;
        if (len < 1)
        {
            len = 1;
        }
        std::cout << std::left << std::setw(14) << stat[i].word << '|';
        for (int k = 0; k < len; k++)
        {
            std::cout << '#';
        }
        std::cout << ' ' << stat[i].count << '\n';
    }
}

// 问用户要显示前多少条。直接回车用默认值 10，输入不合法就重新问。
int readTopN()
{
    const int defaultN = 10;
    std::string line;
    for (;;)
    {
        std::cout << "要显示前多少个？（直接回车默认 " << defaultN << "）: ";
        if (!std::getline(std::cin, line))
        {
            return defaultN;
        }

        std::size_t begin = line.find_first_not_of(" \t\r");
        if (begin == std::string::npos)
        {
            return defaultN;
        }
        std::size_t end = line.find_last_not_of(" \t\r");
        std::string token = line.substr(begin, end - begin + 1);

        std::istringstream iss(token);
        long long value = 0;
        char extra = 0;
        if ((iss >> value) && !(iss >> extra) && value > 0 &&
            value <= std::numeric_limits<int>::max())
        {
            return (int)value;
        }
        std::cout << "请输入正整数（直接回车使用默认 10）\n";
    }
}

// 把全部词频写到文件里，一行一个
bool saveToFile(const WordStat& stat, const std::string& fileName)
{
    std::ofstream out(fileName.c_str());
    if (!out.is_open())
    {
        return false;
    }
    out << "word\tcount\n";
    for (int i = 0; i < stat.size(); i++)
    {
        out << stat[i].word << '\t' << stat[i].count << '\n';
    }
    out.close();
    return true;
}

void printInfo(const WordStat& stat, const TextReader& reader)
{
    std::cout << "总词数      " << stat.totalWords() << '\n';
    std::cout << "不重复词数  " << stat.distinctWords() << '\n';
    std::cout << "平均词长    " << std::fixed << std::setprecision(2)
              << stat.averageLength() << '\n';
    std::cout << "读过行数    " << reader.getLineCount() << '\n';
    std::cout << "跳过空行    " << reader.getSkippedLineCount() << '\n';
}

int main()
{
    TextReader reader;
    WordCounter counter;
    WordStat stat;
    std::string currentFile;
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
        std::cout << "6 画词频柱状图\n";
        std::cout << "7 统计信息\n";
        std::cout << "0 退出\n";
        std::cout << "请选择: ";
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            std::cout << "输入的不是数字\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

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
            int skipped = 0;
            while (reader.readLine(line))
            {
                words.clear();
                reader.splitLine(line, words);

                bool added = false;
                for (std::size_t i = 0; i < words.size(); i++)
                {
                    std::string w = TextReader::filterWord(words[i]);
                    if (w.empty())
                    {
                        continue;
                    }
                    counter.insert(w);
                    reader.addWordCount(1);
                    added = true;
                }
                if (!added)
                {
                    skipped++;
                    reader.addSkippedLine();
                }
            }
            reader.close();

            stat.load(counter);
            currentFile = fileName;
            loaded = true;

            Sorter::resetCompareCount();
            std::vector<WordItem> temp = stat.getItems();
            Sorter::sortByFreq(temp);
            stat.editableItems() = temp;

            std::cout << "读完了，共 " << stat.distinctWords() << " 个不同的词，"
                      << "空的或者切不出词的行有 " << skipped << " 行\n";
        }
        else if (choice == 2)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            if (saveToFile(stat, "result.txt"))
            {
                std::cout << "已经写到 result.txt\n";
            }
            else
            {
                std::cout << "写文件失败\n";
            }
        }
        else if (choice == 3)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            printTopWords(stat, readTopN());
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
            std::vector<WordItem> temp = stat.getItems();
            Sorter::sortByWord(temp);
            int n = readTopN();
            if (n > (int)temp.size())
            {
                n = (int)temp.size();
            }
            std::cout << "按字母排的前 " << n << " 个\n";
            std::cout << "序号  单词                次数\n";
            std::cout << "--------------------------------\n";
            for (int i = 0; i < n; i++)
            {
                std::cout << std::setw(3) << i + 1 << "   ";
                std::cout << std::left << std::setw(18) << temp[i].word;
                std::cout << std::right << std::setw(6) << temp[i].count << '\n';
            }
        }
        else if (choice == 6)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            drawBarChart(stat, readTopN());
        }
        else if (choice == 7)
        {
            if (!loaded)
            {
                std::cout << "还没有统计数据，先读一个文件\n";
                continue;
            }
            printInfo(stat, reader);
        }
        else
        {
            std::cout << "没有这个选项\n";
        }
    }

    std::cout << "再见\n";
    return 0;
}
