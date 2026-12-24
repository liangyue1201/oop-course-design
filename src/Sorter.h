#ifndef SORTER_H
#define SORTER_H

#include <vector>
#include "WordCounter.h"

// 排序单独拎出来一个类，是因为两种排法以后可能还要加，
// 放在 WordStat 里面会让那个类越来越杂。
class Sorter
{
public:
    // 按频次从高到低排（带提前退出的冒泡），频次一样的话按字母排
    static void sortByFreq(std::vector<WordItem>& items);

    // 按字母顺序排（插入排序）
    static void sortByWord(std::vector<WordItem>& items);

    // 记一下一共比较了多少次，写报告要用
    static long long getCompareCount() { return s_compareCount; }
    static void resetCompareCount() { s_compareCount = 0; }

private:
    static long long s_compareCount;
};

#endif
