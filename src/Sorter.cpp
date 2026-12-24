#include "Sorter.h"
#include "WordStat.h"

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

            // 频次低的往后冒；频次一样时按字母排，结果才稳定可重复
            bool needSwap = items[j] < items[j + 1];
            if (items[j].count == items[j + 1].count &&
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

// [AI辅助] 用途：按字母排序由冒泡改为插入排序，使两种排序采用不同算法。
void Sorter::sortByWord(std::vector<WordItem>& items)
{
    // 按字母排序用插入排序：前面的部分保持有序，后面的词逐个插进去。
    // 词表接近有序时很快；数据量只有两千多，最坏 O(n^2) 也足够。
    for (std::size_t i = 1; i < items.size(); i++)
    {
        WordItem key = items[i];
        std::size_t j = i;
        while (j > 0)
        {
            s_compareCount++;
            if (items[j - 1].word <= key.word)
            {
                break;
            }
            items[j] = items[j - 1];
            j--;
        }
        items[j] = key;
    }
}
