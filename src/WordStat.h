#ifndef WORDSTAT_H
#define WORDSTAT_H

#include <iostream>
#include <string>
#include <vector>
#include "WordCounter.h"

// 两个词条按频次比大小，返回 true 表示 a 的频次比 b 小。
// 参数用 const 引用是因为传值要整个拷贝一遍字符串，白花时间；
// 返回值用 bool 是因为比较的结果只有真和假。
bool operator<(const WordItem& a, const WordItem& b);

// 统计结果。WordCounter 收完词之后，把表整个拷一份进来，
// 以后排序、输出都在这个副本上做，原始的表不动。
class WordStat
{
public:
    WordStat();
    explicit WordStat(const WordCounter& counter);

    void load(const WordCounter& counter);
    void clear();

    // 按词查频次，没有这个词返回 0
    int operator[](const std::string& word) const;

    // 按位置取第 i 个词条
    const WordItem& operator[](int index) const;

    // 两个结果集比大小，词条多的算大
    bool operator<(const WordStat& other) const;

    // 输出全部词条，一行一个，格式是词 空格 次数
    friend std::ostream& operator<<(std::ostream& os, const WordStat& stat);

    int size() const { return (int)m_items.size(); }
    const std::vector<WordItem>& getItems() const { return m_items; }

    // [AI辅助] 用途：移除可变数组接口，只保留这个受控入口。
    // 只调整统计结果内部的顺序，不把可变引用交给外部。
    void sortByFrequency();

    // 三项统计
    int totalWords() const { return m_totalWords; }
    int distinctWords() const { return (int)m_items.size(); }
    double averageLength() const;

private:
    std::vector<WordItem> m_items;
    int m_totalWords;
    long long m_totalLetters;   // 所有词的字母数加起来，算平均词长要用
};

#endif
