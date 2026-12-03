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
    while (reader.readLine(line))
    {
        reader.splitLine(line, words);
    }
    reader.close();

    std::cout << "一共切出 " << words.size() << " 个词\n";
    std::cout << "前 30 个看看：\n";
    for (std::size_t i = 0; i < words.size() && i < 30; i++)
    {
        std::cout << words[i] << ' ';
    }
    std::cout << '\n';

    return 0;
}
