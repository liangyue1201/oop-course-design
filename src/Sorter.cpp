#include "Sorter.h"

long long Sorter::s_compareCount = 0;

void Sorter::sortByFreq(std::vector<WordItem>& items)
{
    int n = (int)items.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            s_compareCount++;

            // 频次低的往后冒。频次一样的时候按字母排，
            // 不然每次跑出来的顺序都不一样，没法对比
            bool needSwap = false;
            if (items[j].count < items[j + 1].count)
            {
                needSwap = true;
            }
            else if (items[j].count == items[j + 1].count &&
                     items[j].word > items[j + 1].word)
            {
                needSwap = true;
            }

            if (needSwap)
            {
                WordItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}

void Sorter::sortByWord(std::vector<WordItem>& items)
{
    int n = (int)items.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            s_compareCount++;
            if (items[j].word > items[j + 1].word)
            {
                WordItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}
