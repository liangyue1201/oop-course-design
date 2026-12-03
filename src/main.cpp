#include <iostream>
#include <string>
#include <vector>

#include "TextReader.h"

int main()
{
    TextReader reader;
    if (!reader.open("letter.txt"))
    {
        std::cout << "打不开 letter.txt\n";
        return 1;
    }

    std::vector<std::string> words;
    std::string line;
    int skipped = 0;

    while (reader.readLine(line))
    {
        std::vector<std::string> temp;
        reader.splitLine(line, temp);

        if (temp.empty())
        {
            skipped++;
            continue;
        }

        for (std::size_t i = 0; i < temp.size(); i++)
        {
            std::string w = TextReader::filterWord(temp[i]);
            if (!w.empty())
            {
                words.push_back(w);
            }
        }
    }
    reader.close();

    std::cout << "词数 " << words.size() << "，空行 " << skipped << "\n";
    std::cout << "前 40 个：\n";
    for (std::size_t i = 0; i < words.size() && i < 40; i++)
    {
        std::cout << words[i] << ' ';
    }
    std::cout << '\n';

    return 0;
}
