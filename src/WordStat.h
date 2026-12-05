#ifndef WORDSTAT_H
#define WORDSTAT_H

#include <string>
#include <vector>
#include "WordCounter.h"

// 统计结果。WordCounter 收完词之后，把表整个拷一份进来，
// 以后排序、输出都在这个副本上做，原始的表不动。
// 这样统计结果只读，不会被排序弄乱。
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

    int size() const { return (int)m_items.size(); }
    const std::vector<WordItem>& getItems() const { return m_items; }

    // 排序要在结果上做，所以这里开一个口子给 Sorter 用
    std::vector<WordItem>& editableItems() { return m_items; }

private:
    std::vector<WordItem> m_items;
    int m_totalWords;
};

#endif
