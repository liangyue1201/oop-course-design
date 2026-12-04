#include "WordCounter.h"

WordCounter::WordCounter()
{
    m_head = 0;
    m_tail = 0;
    m_size = 0;
    m_totalWords = 0;
}

WordCounter::~WordCounter()
{
    clear();
}

void WordCounter::clear()
{
    WordNode* p = m_head;
    while (p != 0)
    {
        WordNode* next = p->next;
        delete p;
        p = next;
    }
    m_head = 0;
    m_tail = 0;
    m_size = 0;
    m_totalWords = 0;
}

WordNode* WordCounter::find(const std::string& word)
{
    WordNode* p = m_head;
    while (p != 0)
    {
        if (p->item.word == word)
        {
            return p;
        }
        p = p->next;
    }
    return 0;
}

void WordCounter::insert(const std::string& word)
{
    if (word.empty())
    {
        return;
    }

    m_totalWords++;

    WordNode* node = find(word);
    if (node != 0)
    {
        node->item.count++;
        return;
    }

    WordNode* fresh = new WordNode;
    fresh->item.word = word;
    fresh->item.count = 1;
    fresh->next = 0;

    if (m_tail == 0)
    {
        m_head = fresh;
        m_tail = fresh;
    }
    else
    {
        m_tail->next = fresh;
        m_tail = fresh;
    }
    m_size++;
}

int WordCounter::count(const std::string& word)
{
    WordNode* node = find(word);
    if (node == 0)
    {
        return 0;
    }
    return node->item.count;
}
