#include "serialxml.h"
#include "../purbleplace/xmlnode.h"
#include "highscore.h"
#include "gamestat.h"
#include "solitairetileinfo.h"
#include <wchar.h>
#include <stdlib.h>

// FUNCTION: MAHJONG 0x01018cac
SerialXML::SerialXML() : indentLength(0), root(0)
{
    buffer.SetAllocLength(0xFDE8);
    root = new XmlNode();
}

// FUNCTION: MAHJONG 0x01018d1a
SerialXML::~SerialXML()
{
    delete root;
    root = 0;
}

// FUNCTION: MAHJONG 0x01018d66
void SerialXML::PrintTabs()
{
    for (int i = 0; i < indentLength; ++i)
        buffer.AppendF(L"\t");
}

// FUNCTION: MAHJONG 0x01018d8e
void SerialXML::WriteStartTag(const wchar_t* tag, bool newLine)
{
    if (tag)
    {
        PrintTabs();
        buffer.AppendF(L"<%s>", tag);
    }
    if (newLine)
    {
        buffer.AppendF(L"\n");
        ++indentLength;
    }
}

// FUNCTION: MAHJONG 0x01018dd3
void SerialXML::WriteEndTag(const wchar_t* tag, bool newLine)
{
    if (newLine)
    {
        --indentLength;
        PrintTabs();
    }
    if (tag)
        buffer.AppendF(L"</%s>\n", tag);
}

// FUNCTION: MAHJONG 0x01018e08
void SerialXML::WriteStr(const wchar_t* text)
{
    buffer += text;
}

// FUNCTION: MAHJONG 0x01018e16
void SerialXML::WriteInt(int value)
{
    buffer.AppendF(L"%d", value);
}

// FUNCTION: MAHJONG 0x01018e33
void SerialXML::ToXML(float value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(L"%f", value);
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x01018e6f
void SerialXML::ToXML(unsigned int value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(L"%d", value);
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x01018ea6
void SerialXML::ToXML(__int64 value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(L"%I64u", value);
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x01018ee0
void SerialXML::ToXML(bool value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(L"%s", value ? L"true" : L"false");
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x01018f25
bool SerialXML::FromXML(unsigned int& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = wcstoul(text, 0, 10);
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01018f61
bool SerialXML::FromXML(int& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = wcstol(text, 0, 10);
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01018f9d
bool SerialXML::FromXML(__int64& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = _wcstoi64(text, 0, 10);
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01018fc9
bool SerialXML::FromXML(float& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = static_cast<float>(_wtof(text));
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01019000
bool SerialXML::FromXML(bool& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = _wcsicmp(text, L"true") == 0;
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01019043
bool SerialXML::FromXML(Str& value, const XmlNode* node)
{
    if (node)
    {
        wchar_t* text = node->GetNodeValue();
        if (text)
        {
            value = text;
            delete[] text;
            return true;
        }
    }
    return false;
}

// FUNCTION: MAHJONG 0x01019076
bool SerialXML::RemoveFile(const wchar_t* fileName, unsigned long csidl)
{
    return stash.RemoveFile(fileName, csidl);
}

// FUNCTION: MAHJONG 0x01019084
bool SerialXML::FileExists(const wchar_t* fileName, unsigned long csidl)
{
    return stash.FileExists(fileName, csidl);
}

// FUNCTION: MAHJONG 0x010190ce
void SerialXML::ToXML(Array<HighScore*>& values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    for (unsigned int i = 0; i < values.count; ++i)
    {
        buffer.AppendF(L"\n");
        values.data[i]->ToXML(this);
    }
    WriteEndTag(tag, false);
}

void SerialXML::ToXML(Array<GameStat*>& values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    for (unsigned int i = 0; i < values.count; ++i)
    {
        buffer.AppendF(L"\n");
        values.data[i]->ToXML(this);
    }
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x0101911d
void SerialXML::ToXML(Array<SolitaireTileInfo*>& values, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    for (unsigned int i = 0; i < values.count; ++i)
    {
        buffer.AppendF(L"\n");
        values.data[i]->ToXML(this);
    }
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x0101916d
void SerialXML::ToXML(Str& value, const wchar_t* tag)
{
    WriteStartTag(tag, false);
    buffer.AppendF(L"%s", value.text);
    WriteEndTag(tag, false);
}

// FUNCTION: MAHJONG 0x01019543
bool SerialXML::ReadFile(const wchar_t* fileName, unsigned long csidl)
{
    Reset();
    if (stash.LoadFile(fileName, csidl))
    {
        unsigned int size = 0;
        char* data = 0;
        if (stash.GetBuffer(0, &size, &data) && data && size)
        {
            root = new XmlNode();
            if (root && !root->LoadXmlRaw(reinterpret_cast<const unsigned char*>(data), size))
            {
                delete root;
                root = 0;
            }
        }
        stash.RemoveFile(fileName, csidl);
    }
    else
    {
        stash.RemoveFile(fileName, csidl);
    }
    return root != 0;
}

// FUNCTION: MAHJONG 0x0101962a
bool SerialXML::WriteFile(const wchar_t* fileName, unsigned long csidl, bool backup)
{
    int count = WideCharToMultiByte(CP_ACP, 0, buffer.text, buffer.length, 0, 0, 0, 0);
    if (count < 0)
        count = 0;
    char* text = new char[count + 1];
    if (!text)
        return false;
    if (count)
        WideCharToMultiByte(CP_ACP, 0, buffer.text, buffer.length, text, count, 0, 0);
    text[count] = 0;
    stash.SetBuffer(0, static_cast<unsigned int>(count), text);
    bool result = stash.SaveFile(fileName, csidl, backup);
    delete[] text;
    return result;
}

// FUNCTION: MAHJONG 0x01019740
bool SerialXML::FromXML(Array<HighScore*>& values, const XmlNode* node)
{
    for (unsigned int i = 0; i < values.count; ++i)
    {
        delete values.data[i];
        values.data[i] = 0;
    }
    values.count = 0;
    if (node)
    {
        for (unsigned int i = 0; i < node->GetChildCount(); ++i)
        {
            HighScore* value = new HighScore();
            const XmlNode* child = node->GetChild(i);
            if (!value->FromXML(this, child))
            {
                delete value;
                return false;
            }
            values.Add(value);
        }
        return true;
    }
    return false;
}

// FUNCTION: MAHJONG 0x010197e4
bool SerialXML::FromXML(Array<GameStat*>& values, const XmlNode* node)
{
    for (unsigned int i = 0; i < values.count; ++i)
    {
        delete values.data[i];
        values.data[i] = 0;
    }
    values.count = 0;
    if (node)
    {
        for (unsigned int i = 0; i < node->GetChildCount(); ++i)
        {
            GameStat* value = new GameStat();
            const XmlNode* child = node->GetChild(i);
            if (!value->FromXML(this, child))
            {
                delete value;
                return false;
            }
            values.Add(value);
        }
        return true;
    }
    return false;
}

// FUNCTION: MAHJONG 0x01019896
bool SerialXML::FromXML(Array<SolitaireTileInfo*>& values, const XmlNode* node)
{
    for (unsigned int i = 0; i < values.count; ++i)
    {
        delete values.data[i];
        values.data[i] = 0;
    }
    values.count = 0;
    if (node)
    {
        for (unsigned int i = 0; i < node->GetChildCount(); ++i)
        {
            SolitaireTileInfo* value = new SolitaireTileInfo();
            const XmlNode* child = node->GetChild(i);
            if (!value->FromXML(this, child))
            {
                delete value;
                return false;
            }
            values.Add(value);
        }
        return true;
    }
    return false;
}
