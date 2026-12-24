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
    // [AI辅助] 用途：补充 const，明确该函数不修改对象状态。
    void splitLine(const std::string& line, std::vector<std::string>& words) const;

    // 切出来之后再验一遍，不合规的返回空串表示丢掉
    static std::string filterWord(const std::string& raw);

    int getLineCount() const { return m_lineCount; }
    int getSkippedLineCount() const { return m_skippedLineCount; }
    int getWordCount() const { return m_wordCount; }

    // 每收下一个有效词手动加一下，用来核对总词数
    void addWordCount(int n) { m_wordCount += n; }
    void addSkippedLine() { m_skippedLineCount++; }

    bool isOpen() const { return m_opened; }

private:
    std::ifstream m_file;
    std::string m_fileName;
    int m_lineCount;
    int m_skippedLineCount;
    int m_wordCount;
    bool m_opened;
};

#endif
