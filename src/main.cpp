#include <chrono>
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
    std::cout << "总词数 " << counter.totalWords() << "，不同的词 "
              << stat.size() << " 个\n";

    // 两种排法各跑一次，看看冒泡排两千多个元素要多久
    std::vector<WordItem> byFreq = stat.getItems();
    Sorter::resetCompareCount();
    std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();
    Sorter::sortByFreq(byFreq);
    std::chrono::steady_clock::time_point t2 = std::chrono::steady_clock::now();

    std::vector<WordItem> byWord = stat.getItems();
    std::chrono::steady_clock::time_point t3 = std::chrono::steady_clock::now();
    Sorter::sortByWord(byWord);
    std::chrono::steady_clock::time_point t4 = std::chrono::steady_clock::now();
    long long compares = Sorter::getCompareCount();

    long long ms1 = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count();
    long long ms2 = std::chrono::duration_cast<std::chrono::milliseconds>(t4 - t3).count();
    std::cout << "按频次排序 " << ms1 << " 毫秒\n";
    std::cout << "按字母排序 " << ms2 << " 毫秒\n";
    std::cout << "两次加起来比较了 " << compares << " 次\n";

    std::cout << "\n按频次前 10：\n";
    for (int i = 0; i < 10 && i < (int)byFreq.size(); i++)
    {
        std::cout << byFreq[i].word << ' ' << byFreq[i].count << '\n';
    }

    std::cout << "\n按字母前 10：\n";
    for (int i = 0; i < 10 && i < (int)byWord.size(); i++)
    {
        std::cout << byWord[i].word << ' ' << byWord[i].count << '\n';
    }

    return 0;
}
