#ifndef WORDCOUNTER_H
#define WORDCOUNTER_H

#include <string>
#include <vector>

// 一条记录，一个词加上它出现的次数
struct WordItem
{
    std::string word;
    int count;
};

// 存放词频表的地方。
// 第一版用的是链表，插一个词要把整条链走一遍，一万多个词跑下来太慢，
// 后来内部换成动态数组，查找还是从头比，但是内存连续，cache 友好很多。
class WordCounter
{
public:
    WordCounter();

    void clear();

    // 插入一个词，表里已经有了就把次数加一
    void insert(const std::string& word);

    // 找词，找到返回下标，找不到返回 -1
    int find(const std::string& word) const;

    // 查某个词出现了几次，没有这个词就是 0
    int count(const std::string& word) const;

    int size() const { return (int)m_items.size(); }
    int totalWords() const { return m_totalWords; }

    const std::vector<WordItem>& getItems() const { return m_items; }

private:
    std::vector<WordItem> m_items;
    int m_totalWords;   // 所有词加起来的总数，不去重
};

#endif
