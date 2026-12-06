#include "WordStat.h"

bool operator<(const WordItem& a, const WordItem& b)
{
    return a.count < b.count;
}

WordStat::WordStat()
{
    m_totalWords = 0;
}

WordStat::WordStat(const WordCounter& counter)
{
    m_totalWords = 0;
    load(counter);
}

void WordStat::load(const WordCounter& counter)
{
    m_items = counter.getItems();
    m_totalWords = counter.totalWords();
}

void WordStat::clear()
{
    m_items.clear();
    m_totalWords = 0;
}

int WordStat::operator[](const std::string& word) const
{
    for (std::size_t i = 0; i < m_items.size(); i++)
    {
        if (m_items[i].word == word)
        {
            return m_items[i].count;
        }
    }
    return 0;
}

const WordItem& WordStat::operator[](int index) const
{
    return m_items[index];
}

bool WordStat::operator<(const WordStat& other) const
{
    return m_items.size() < other.m_items.size();
}

std::ostream& operator<<(std::ostream& os, const WordStat& stat)
{
    const std::vector<WordItem>& items = stat.getItems();
    for (std::size_t i = 0; i < items.size(); i++)
    {
        os << items[i].word << ' ' << items[i].count << '\n';
    }
    return os;
}
