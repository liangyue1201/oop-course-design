#include "WordCounter.h"

WordCounter::WordCounter()
{
    m_totalWords = 0;
}

void WordCounter::clear()
{
    m_items.clear();
    m_totalWords = 0;
}

int WordCounter::find(const std::string& word) const
{
    for (std::size_t i = 0; i < m_items.size(); i++)
    {
        if (m_items[i].word == word)
        {
            return (int)i;
        }
    }
    return -1;
}

void WordCounter::insert(const std::string& word)
{
    if (word.empty())
    {
        return;
    }

    m_totalWords++;

    int index = find(word);
    if (index >= 0)
    {
        m_items[index].count++;
        return;
    }

    WordItem item;
    item.word = word;
    item.count = 1;
    m_items.push_back(item);
}

int WordCounter::count(const std::string& word) const
{
    int index = find(word);
    if (index < 0)
    {
        return 0;
    }
    return m_items[index].count;
}
