#include "book.h"
#include "dxut.h"
#include <stdlib.h>
#include <string.h>

// FUNCTION: CHESS 0x0102ed13
void Book::ResetBook()
{
    if (m_moveText)
        delete m_moveText;
    m_moveText = 0;
    m_moveText = new Str(L"");
    m_enabled = true;
}

// FUNCTION: CHESS 0x0102ed60
void Book::NotifyMove(Move move)
{
    if (m_enabled)
    {
        Str text;
        text.Format(L"%c%c%c%c", static_cast<unsigned short>(move.fromX + 97),
                    static_cast<unsigned short>(56 - move.fromY), static_cast<unsigned short>(move.toX + 97),
                    static_cast<unsigned short>(56 - move.toY));
        *m_moveText += text;
    }
}

// FUNCTION: CHESS 0x0102ee5b
Move Book::GetMoveFromText(const wchar_t* text)
{
    Move move;
    move.moveType = 6;
    move.fromX = text[0] - 97;
    move.fromY = 56 - text[1];
    move.toX = text[2] - 97;
    move.toY = 56 - text[3];
    return move;
}

// FUNCTION: CHESS 0x0102ee9d
Book::Book()
{
    m_moveText = 0;
    m_buffer.m_pData = 0;
    m_buffer.m_nSize = 0;
    m_enabled = true;
    m_moveText = new Str(L"");
    {
        Str filename(L"Media\\Chess.opn");
        Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(filename, m_buffer);
    }
    if (m_buffer.m_pData)
    {
        m_data = static_cast<const unsigned char*>(m_buffer.m_pData);
        m_dataSize = m_buffer.m_nSize;
    }
    else
    {
        m_enabled = false;
    }
}

// FUNCTION: CHESS 0x0102ef31
Book::~Book()
{
    if (m_moveText)
        delete m_moveText;
    m_moveText = 0;
}

// FUNCTION: CHESS 0x0102f045
bool Book::FindNextMove(Str* moveText)
{
    if (!m_buffer.m_pData)
        return false;
    if (static_cast<int>(m_moveText->length) > 0xFA)
        return false;
    CGrowableArray<Str> candidates;
    int pos = 0;
    int matchLength = static_cast<int>(m_moveText->length);
    int dataSize = m_dataSize;
    if (dataSize <= 0)
        return false;
    do
    {
        char ascii[1028];
        int count = 0;
        char c = 0;
        for (;;)
        {
            if (pos >= dataSize || count >= 1024)
                break;
            c = static_cast<char>(m_data[pos++]);
            if ((c >= 'a' && c <= 'h') || static_cast<unsigned char>(c - '1') <= 7u)
                ascii[count++] = c;
            if (c == '\n')
                break;
        }
        ascii[count] = 0;
        if (count && count < 1024)
        {
            wchar_t wide[1026];
            size_t converted;
            mbstowcs_s(&converted, wide, count + 1, ascii, count + 1);
            Str line(wide);
            bool matched = false;
            if (static_cast<int>(line.length) >= matchLength + 4)
            {
                Str prefix = line.SubString(0, matchLength);
                matched = m_moveText->Equals(prefix);
            }
            if (matched)
            {
                wchar_t moveChars[5];
                memcpy(moveChars, &wide[matchLength], 4 * sizeof(wchar_t));
                moveChars[4] = 0;
                if (static_cast<unsigned short>(moveChars[0] - L'a') <= 7u &&
                    static_cast<unsigned short>(moveChars[1] - L'1') <= 7u &&
                    static_cast<unsigned short>(moveChars[2] - L'a') <= 7u &&
                    static_cast<unsigned short>(moveChars[3] - L'1') <= 7u)
                {
                    Str candidate(moveChars);
                    candidates.Add(candidate);
                }
            }
        }
        else
        {
            ++pos;
        }
        dataSize = m_dataSize;
    } while (pos < dataSize);
    if (candidates.GetSize() > 0)
    {
        int index = DXUTGetRandom() % candidates.GetSize();
        *moveText = candidates.GetAt(index);
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x0102f29d
Move Book::GetNextMove()
{
    Move result;
    if (!m_buffer.m_pData)
        return result;
    Str moveText;
    if (FindNextMove(&moveText))
    {
        if (m_enabled)
            result = GetMoveFromText(moveText.text);
    }
    return result;
}
