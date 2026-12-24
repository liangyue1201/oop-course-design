#include "WordStat.h"
#include "Sorter.h"

bool operator<(const WordItem& a, const WordItem& b)
{
    return a.count < b.count;
}

WordStat::WordStat()
{
    m_totalWords = 0;
    m_totalLetters = 0;
}

WordStat::WordStat(const WordCounter& counter)
{
    m_totalWords = 0;
    m_totalLetters = 0;
    load(counter);
}

void WordStat::load(const WordCounter& counter)
{
    m_items = counter.getItems();
    m_totalWords = counter.totalWords();

    m_totalLetters = 0;
    for (std::size_t i = 0; i < m_items.size(); i++)
    {
        // 词长按字母数算，撇号不算在内
        for (std::size_t k = 0; k < m_items[i].word.size(); k++)
        {
            char c = m_items[i].word[k];
            if (c != '\'')
            {
                m_totalLetters += 1LL * m_items[i].count;
            }
        }
    }
}

void WordStat::clear()
{
    m_items.clear();
    m_totalWords = 0;
    m_totalLetters = 0;
}

// [AI辅助] 用途：通过 Sorter::sortByFreq 操作副本，不再暴露可变数组。
void WordStat::sortByFrequency()
{
    Sorter::sortByFreq(m_items);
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

double WordStat::averageLength() const
{
    if (m_totalWords == 0)
    {
        return 0.0;
    }
    return (double)m_totalLetters / (double)m_totalWords;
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
