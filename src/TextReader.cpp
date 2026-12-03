#include "TextReader.h"
#include <cctype>

TextReader::TextReader()
{
    m_lineCount = 0;
    m_opened = false;
}

TextReader::~TextReader()
{
    close();
}

bool TextReader::open(const std::string& fileName)
{
    close();
    m_file.open(fileName.c_str());
    if (!m_file.is_open())
    {
        m_opened = false;
        return false;
    }
    m_fileName = fileName;
    m_opened = true;
    m_lineCount = 0;
    return true;
}

void TextReader::close()
{
    if (m_file.is_open())
    {
        m_file.close();
    }
    m_opened = false;
}

bool TextReader::readLine(std::string& line)
{
    if (!m_opened)
    {
        return false;
    }
    if (!std::getline(m_file, line))
    {
        return false;
    }
    m_lineCount++;
    return true;
}

// 先写个最简单的版本，碰到不是字母的就断开
void TextReader::splitLine(const std::string& line, std::vector<std::string>& words)
{
    std::string current;

    for (std::size_t i = 0; i < line.size(); i++)
    {
        unsigned char ch = (unsigned char)line[i];
        if (std::isalpha(ch))
        {
            current += (char)ch;
        }
        else if (!current.empty())
        {
            words.push_back(current);
            current.clear();
        }
    }

    if (!current.empty())
    {
        words.push_back(current);
    }
}
