#include <new>
#include "serialxml.h"
#include "highscore.h"
#include "gamestat.h"
#include "strings.h"
#include "error.h"
#include "../purbleplace/xmlnode.h"
#include <wchar.h>
#include <stdlib.h>
#include <stdio.h>

// GLOBAL: MINESWEEPER 0x01073658
wchar_t g_serialXmlNumberBuffer[256];

// FUNCTION: MINESWEEPER 0x01017217
SerialXML::SerialXML() : indentLength(0), root(0)
{
    buffer.SetAllocLength(2500);
}

// FUNCTION: MINESWEEPER 0x010179a7
void SerialXML::Cleanup()
{
    if (root)
    {
        delete root;
        root = 0;
    }
}

// FUNCTION: MINESWEEPER 0x01017f9f
SerialXML::~SerialXML()
{
    Cleanup();
}

// FUNCTION: MINESWEEPER 0x0101b09b
void SerialXML::PrintTabs()
{
    for (int i = 0; i < indentLength; ++i)
        buffer.AppendF(strTab);
}

// FUNCTION: MINESWEEPER 0x0101b0c1
void SerialXML::WriteStartTag(const wchar_t* tag, bool newLine)
{
    if (tag)
    {
        PrintTabs();
        buffer.AppendF(strS_0, tag);
    }
    if (newLine)
    {
        buffer.AppendF(strNewline);
        ++indentLength;
    }
}

// FUNCTION: MINESWEEPER 0x0101b105
void SerialXML::WriteEndTag(const wchar_t* tag, bool newLine)
{
    if (newLine)
    {
        --indentLength;
        PrintTabs();
    }
    if (tag)
        buffer.AppendF(strS_2, tag);
}

// FUNCTION: MINESWEEPER 0x0101b139
void SerialXML::ToXML(int value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strD, value);
    WriteEndTag(tag, false);
}

void SerialXML::ToXML(unsigned int value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strD, value);
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b170
void SerialXML::ToXML(float value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strFloatF, value);
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b1ac
void SerialXML::ToXML(bool value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strS_1, value ? strTrue : strFalse);
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b1f1
void SerialXML::ToXML(__int64 value, const wchar_t* tag)
{
    swprintf_s(g_serialXmlNumberBuffer, 256, strI64u, value);
    WriteStartTag(tag, false);
    buffer.AppendF(strS_1, g_serialXmlNumberBuffer);
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b248
bool SerialXML::FromXML(unsigned int& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = wcstoul(text, 0, 10);
            delete text;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b284
bool SerialXML::FromXML(int& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = wcstol(text, 0, 10);
            delete text;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b2c0
bool SerialXML::FromXML(float& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = static_cast<float>(wcstod(text, 0));
            delete text;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b2fa
bool SerialXML::FromXML(bool& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = _wcsicmp(text, strTrue) == 0;
            delete text;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b33d
bool SerialXML::FromXML(__int64& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = _wcstoui64(text, 0, 10);
            delete text;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b37c
bool SerialXML::RemoveFile(const wchar_t* fileName, unsigned long csidl)
{
    stash.Cleanup();
    return stash.RemoveFile(fileName, csidl);
}

// FUNCTION: MINESWEEPER 0x0101b39e
bool SerialXML::FileExists(const wchar_t* fileName, unsigned long csidl)
{
    stash.Cleanup();
    return stash.FileExists(fileName, csidl);
}

// FUNCTION: MINESWEEPER 0x0101b3c0
void SerialXML::ToXML(Array<Array<ETileStatus>*>* values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strNewline);
    for (unsigned int i = 0; i < values->count; ++i)
    {
        Array<ETileStatus>* row = values->data[i];
        for (unsigned int j = 0; j < row->count; ++j)
        {
            ETileStatus* cell = &row->data[j];
            buffer.AppendF(Str::FromNumber(static_cast<int>(*cell)).text);
            if (j + 1 < row->count)
                buffer.AppendF(strComma);
        }
        buffer.AppendF(strNewline);
    }
    PrintTabs();
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b48e
void SerialXML::ToXML(Array<Array<bool>*>* values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(strNewline);
    for (unsigned int i = 0; i < values->count; ++i)
    {
        Array<bool>* row = values->data[i];
        for (unsigned int j = 0; j < row->count; ++j)
        {
            buffer.AppendF(row->data[j] ? strT : strF);
            if (j + 1 < row->count)
                buffer.AppendF(strComma);
        }
        buffer.AppendF(strNewline);
    }
    PrintTabs();
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b549
void SerialXML::ToXML(Array<GameStat*>& values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    for (unsigned int i = 0; i < values.count; ++i)
    {
        buffer.AppendF(strNewline);
        values.data[i]->ToXML(this);
    }
    WriteEndTag(tag, false);
}

// FUNCTION: MINESWEEPER 0x0101b598
bool SerialXML::WriteFile(const wchar_t* fileName, unsigned long csidl, bool backup)
{
    stash.Cleanup();
    char* text = new char[buffer.length + 1];
    size_t converted;
    wcstombs_s(&converted, text, buffer.length + 1, buffer.text, buffer.length + 1);
    stash.SetBuffer(0, buffer.length, text);
    stash.SaveFile(fileName, csidl, backup);
    if (text)
        delete text;
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b601
const XmlNode* XmlNode::GetChild(unsigned int index) const
{
    if (index >= children.count)
        return 0;
    return children.data[index];
}

// FUNCTION: MINESWEEPER 0x0101b61c
void SerialXML::Reset()
{
    Cleanup();
    indentLength = 0;
    buffer = strString;
    root = 0;
}

// FUNCTION: MINESWEEPER 0x0101b63c
bool SerialXML::FromXML(Array<HighScore*>& values, const XmlNode* node)
{
    for (unsigned int i = 0; i < values.count; ++i)
    {
        delete values.data[i];
        values.data[i] = 0;
    }
    values.count = 0;
    if (!node)
        return true;
    for (unsigned int i = 0; i < node->GetChildCount(); ++i)
    {
        HighScore* score = new HighScore;
        const XmlNode* child = node->GetChild(i);
        if (!score->FromXML(this, child))
        {
            delete score;
            return false;
        }
        values.Add(score);
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b6e0
bool SerialXML::FromXML(Array<GameStat*>& values, const XmlNode* node)
{
    for (unsigned int i = 0; i < values.count; ++i)
    {
        if (values.data[i])
            delete values.data[i];
        values.data[i] = 0;
    }
    values.count = 0;
    if (!node)
        return true;
    for (unsigned int i = 0; i < node->GetChildCount(); ++i)
    {
        GameStat* stat = new GameStat();
        if (!stat->FromXML(this, node->GetChild(i)))
        {
            delete stat;
            return false;
        }
        values.Add(stat);
    }
    return true;
}

// FUNCTION: MINESWEEPER 0x0101b792
bool SerialXML::FromXML(Array<Array<ETileStatus>*>*& values, const XmlNode* node)
{
    if (values)
    {
        for (unsigned int i = 0; i < values->count; ++i)
        {
            if (values->data[i])
                delete values->data[i];
            values->data[i] = 0;
        }
        values->count = 0;
    }
    else
    {
        values = new Array<Array<ETileStatus>*>();
    }
    if (!node)
        return true;
    wchar_t* text = node->GetNodeValue();
    if (!text)
        return false;
    const wchar_t* cursor = text;
    unsigned int rowIndex = 0;
    while (true)
    {
        if (rowIndex > 1000)
        {
            StrErr(Str(strCorruptInvalid), true);
            delete[] text;
            return false;
        }
        Array<ETileStatus>* row = new Array<ETileStatus>();
        values->Add(row);
        bool done = false;
        while (!done)
        {
            if (rowIndex > 1000)
            {
                StrErr(Str(strCorruptInvalid), true);
                delete[] text;
                return false;
            }
            Str token(strString);
            while (*cursor && *cursor != L',' && *cursor != L'\t' && *cursor != L'\n' && *cursor != L'\r' &&
                   *cursor != L' ')
            {
                token.AppendF(strC, *cursor);
                ++cursor;
            }
            if (!*cursor)
                done = true;
            else if (*cursor == L'\n' || *cursor == L'\r')
            {
                done = true;
            }
            else if (*cursor == L',')
            {
                ++cursor;
                unsigned long value = wcstoul(token.text, 0, 10);
                if (value == 0 || value > 12)
                {
                    StrErr(Str(strInvalidDigitIn), true);
                    delete[] text;
                    return false;
                }
                row->Add(static_cast<ETileStatus>(value));
            }
            else
            {
                break;
            }
            if (done)
            {
                unsigned long value = wcstoul(token.text, 0, 10);
                if (value == 0 || value > 12)
                {
                    StrErr(Str(strInvalidDigitIn), true);
                    delete[] text;
                    return false;
                }
                row->Add(static_cast<ETileStatus>(value));
            }
        }
        if (*cursor == L'\n' || *cursor == L'\r')
        {
            while (*cursor == L'\n' || *cursor == L'\r' || *cursor == L'\t' || *cursor == L' ')
                ++cursor;
            ++rowIndex;
            if (!*cursor)
            {
                delete[] text;
                return true;
            }
        }
        else if (done)
        {
            delete[] text;
            return true;
        }
    }
}

// FUNCTION: MINESWEEPER 0x0101ba3a
bool SerialXML::FromXML(Array<Array<bool>*>*& values, const XmlNode* node)
{
    if (values)
    {
        for (unsigned int i = 0; i < values->count; ++i)
        {
            if (values->data[i])
                delete values->data[i];
            values->data[i] = 0;
        }
        values->count = 0;
    }
    else
    {
        values = new Array<Array<bool>*>();
    }
    if (!node)
        return true;
    wchar_t* text = node->GetNodeValue();
    if (!text)
        return true;
    const wchar_t* cursor = text;
    unsigned int rowIndex = 0;
    while (true)
    {
        if (rowIndex > 1000)
        {
            StrErr(Str(strCorruptInvalid), true);
            delete[] text;
            return false;
        }
        Array<bool>* row = new Array<bool>();
        values->Add(row);
        bool lineFinished = false;
        while (!lineFinished)
        {
            if (rowIndex > 1000)
            {
                StrErr(Str(strCorruptInvalid), true);
                delete[] text;
                return false;
            }
            Str token(strString);
            while (*cursor && *cursor != L',' && *cursor != L'\t' && *cursor != L'\n' && *cursor != L'\r' &&
                   *cursor != L' ')
            {
                token.AppendF(strC, *cursor);
                ++cursor;
            }
            if (!*cursor)
            {
                lineFinished = true;
            }
            else if (*cursor == L'\n' || *cursor == L'\r')
            {
                lineFinished = true;
            }
            else if (*cursor == L',')
            {
                ++cursor;
                if (token.Equals(Str(strT)))
                {
                    row->Add(true);
                }
                else if (token.Equals(Str(strF)))
                {
                    row->Add(false);
                }
                else
                {
                    StrErr(Str(strInvalidMineVal), true);
                    delete[] text;
                    return false;
                }
                continue;
            }
            else
            {
                break;
            }
            if (lineFinished)
            {
                if (token.Equals(Str(strT)))
                    row->Add(true);
                else if (token.Equals(Str(strF)))
                    row->Add(false);
                else
                {
                    StrErr(Str(strInvalidMineVal), true);
                    delete[] text;
                    return false;
                }
            }
        }
        if (*cursor == L'\n' || *cursor == L'\r')
        {
            while (*cursor == L'\n' || *cursor == L'\r' || *cursor == L'\t' || *cursor == L' ')
                ++cursor;
            ++rowIndex;
            if (!*cursor)
            {
                delete[] text;
                return true;
            }
        }
        else if (lineFinished)
        {
            delete[] text;
            return true;
        }
    }
}

// FUNCTION: MINESWEEPER 0x0101bd6c
bool SerialXML::ReadFile(const wchar_t* fileName, unsigned long csidl, bool remove)
{
    Reset();
    stash.Cleanup();
    if (stash.LoadFile(fileName, csidl))
    {
        root = new XmlNode();
        unsigned int size = 0;
        char* data;
        stash.GetBuffer(0, &size, &data);
        wchar_t* wide = new wchar_t[size];
        size_t converted;
        mbstowcs_s(&converted, wide, size, data, static_cast<size_t>(-1));
        if (remove)
            stash.RemoveFile(fileName, csidl);
        root->LoadXml(wide, size);
        if (wide)
            delete wide;
    }
    else if (remove)
    {
        stash.RemoveFile(fileName, csidl);
    }
    return root != 0;
}
