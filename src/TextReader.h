#ifndef TEXTREADER_H
#define TEXTREADER_H

#include <fstream>
#include <string>
#include <vector>

// 这个类只干一件事，把文本文件读进来，切成一个一个单词。
// 打开文件、逐行读取、行内分词、非法字符过滤都放在这里，
// 别的类只拿到干净的单词，不用关心文本长什么样。
class TextReader
{
public:
    TextReader();
    ~TextReader();

    bool open(const std::string& fileName);
    void close();

    // 读一行，到文件末尾返回 false
    bool readLine(std::string& line);

    // 把一行切成单词，追加到 words 后面
    void splitLine(const std::string& line, std::vector<std::string>& words);

    int getLineCount() const { return m_lineCount; }
    bool isOpen() const { return m_opened; }

private:
    std::ifstream m_file;
    std::string m_fileName;
    int m_lineCount;
    bool m_opened;
};

#endif
