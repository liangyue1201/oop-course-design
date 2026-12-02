#ifndef WORDCOUNTER_H
#define WORDCOUNTER_H

#include <string>

// 一条记录，一个词加上它出现的次数
struct WordItem
{
    std::string word;
    int count;
};

// 链表节点
struct WordNode
{
    WordItem item;
    WordNode* next;
};

// 存放词频表的地方。先按链表做，题目说链表和动态数组二选一
class WordCounter
{
public:
    WordCounter();
    ~WordCounter();

    void clear();
    void insert(const std::string& word);
    WordNode* find(const std::string& word);
    int count(const std::string& word);

    int size() const { return m_size; }
    int totalWords() const { return m_totalWords; }
    WordNode* head() const { return m_head; }

private:
    WordNode* m_head;
    WordNode* m_tail;
    int m_size;
    int m_totalWords;
};

#endif
