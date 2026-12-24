#include "TextReader.h"
#include <cctype>

TextReader::TextReader()
{
    m_lineCount = 0;
    m_skippedLineCount = 0;
    m_wordCount = 0;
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
    m_skippedLineCount = 0;
    m_wordCount = 0;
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

    // windows 下的换行会在行尾留一个回车，不删掉的话最后一个词会多带一个字符
    if (!line.empty() && line[line.size() - 1] == '\r')
    {
        line.erase(line.size() - 1);
    }

    // utf-8 文件开头可能有 BOM，会粘在第一个词前面，第一行专门处理一次
    if (m_lineCount == 0 && line.size() >= 3 &&
        (unsigned char)line[0] == 0xEF &&
        (unsigned char)line[1] == 0xBB &&
        (unsigned char)line[2] == 0xBF)
    {
        line.erase(0, 3);
    }

    m_lineCount++;
    return true;
}

// [AI辅助] 用途：补充 const，与头文件保持一致。
void TextReader::splitLine(const std::string& line, std::vector<std::string>& words) const
{
    std::string current;
    current.reserve(32);

    std::size_t i = 0;
    while (i < line.size())
    {
        // 这里一定要先转成 unsigned char，char 是有符号的，
        // 碰上非 ascii 字符会变成负数，直接传给 isalpha 是错的
        unsigned char ch = (unsigned char)line[i];

        if (ch < 0x80 && std::isalpha(ch))
        {
            // 统一转小写，The 和 the 得算同一个词
            current += (char)std::tolower(ch);
            i++;
            continue;
        }

        // 单引号和 ` 号：只有夹在两个字母中间才算词的组成部分，比如 don't
        if (ch == '\'' || ch == '`')
        {
            if (!current.empty() && i + 1 < line.size() &&
                std::isalpha((unsigned char)line[i + 1]))
            {
                current += '\'';
                i++;
                continue;
            }
        }

        // 右弯引号在 utf-8 里是 E2 80 99 三个字节，跟单引号一个意思
        if (ch == 0xE2 && i + 2 < line.size() &&
            (unsigned char)line[i + 1] == 0x80 &&
            (unsigned char)line[i + 2] == 0x99)
        {
            if (!current.empty() && i + 3 < line.size() &&
                std::isalpha((unsigned char)line[i + 3]))
            {
                current += '\'';
                i += 3;
                continue;
            }
            i += 3;
            continue;
        }

        // 其余字符一律当分隔符，一个词到这里就结束了
        if (!current.empty())
        {
            words.push_back(current);
            current.clear();
        }
        i++;
    }

    if (!current.empty())
    {
        words.push_back(current);
    }
}

std::string TextReader::filterWord(const std::string& raw)
{
    if (raw.empty())
    {
        return std::string();
    }

    // 数一下里面到底有几个字母，全是数字或者符号的直接扔掉
    std::size_t letters = 0;
    for (std::size_t i = 0; i < raw.size(); i++)
    {
        if (std::isalpha((unsigned char)raw[i]))
        {
            letters++;
        }
    }
    if (letters == 0)
    {
        return std::string();
    }

    // 超过 40 个字符（含撇号）的不是词，一般是编码坏了拼起来的一大串
    if (raw.size() > 40)
    {
        return std::string();
    }

    return raw;
}
