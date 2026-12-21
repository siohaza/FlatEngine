#include "xmlnode.h"
#include <wchar.h>
#include <string.h>

bool XmlNode::LoadXml(const wchar_t* text, unsigned int length)
{
    if (!text || !length || length > 0x3fffffff)
        return false;
    Clear();
    name.Cleanup();
    value.Cleanup();
    name = XmlString();
    value = XmlString();
    ownsBuffer = true;
    buffer = new wchar_t[length + 1];
    memcpy(buffer, text, sizeof(wchar_t) * length);
    buffer[length] = 0;
    bufferLength = length;
    unsigned int consumed;
    return ParseXml(buffer, length, &consumed);
}

static bool IsSpace(wchar_t ch)
{
    return ch == L' ' || ch == L'\r' || ch == L'\n' || ch == L'\t';
}

bool XmlNode::ParseAttributes(wchar_t* tag, unsigned int length)
{
    unsigned int cursor = name.text - tag + name.length;
    while (cursor < length)
    {
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (cursor == length || tag[cursor] == L'/' || tag[cursor] == L'>')
            return true;
        unsigned int start = cursor;
        while (cursor < length && !IsSpace(tag[cursor]) && tag[cursor] != L'=')
            ++cursor;
        unsigned int end = cursor;
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (start == end || cursor == length || tag[cursor++] != L'=')
            return false;
        while (cursor < length && IsSpace(tag[cursor]))
            ++cursor;
        if (cursor == length || (tag[cursor] != L'"' && tag[cursor] != L'\''))
            return false;
        wchar_t quote = tag[cursor++];
        unsigned int first = cursor;
        while (cursor < length && tag[cursor] != quote)
            ++cursor;
        if (cursor == length)
            return false;
        wchar_t saved = tag[end];
        tag[end] = 0;
        if (attributes.Contains(tag + start))
        {
            tag[end] = saved;
            return false;
        }
        XmlString* attribute = new XmlString;
        attribute->text = tag + first;
        attribute->length = cursor - first;
        attributes.Add(tag + start, attribute);
        tag[end] = saved;
        ++cursor;
    }
    return true;
}

static bool SkipMarkup(wchar_t* text, unsigned int length, unsigned int& cursor)
{
    const wchar_t* terminator = 0;
    if (length - cursor >= 4 && !wcsncmp(text + cursor, L"<!--", 4))
        terminator = L"-->";
    else if (length - cursor >= 2 && text[cursor + 1] == L'?')
        terminator = L"?>";
    if (!terminator)
        return false;
    unsigned int size = static_cast<unsigned int>(wcslen(terminator));
    while (length - cursor >= size)
    {
        if (!wcsncmp(text + cursor, terminator, size))
        {
            cursor += size;
            return true;
        }
        ++cursor;
    }
    cursor = length;
    return false;
}

bool XmlNode::ParseXml(wchar_t* text, unsigned int length, unsigned int* consumed)
{
    *consumed = 0;
    unsigned int cursor = 0;
    for (;;)
    {
        while (cursor < length && IsSpace(text[cursor]))
            ++cursor;
        if (cursor == length || text[cursor] != L'<')
            return false;
        if (!SkipMarkup(text, length, cursor))
            break;
    }
    unsigned int start = cursor;
    wchar_t quote = 0;
    while (cursor < length)
    {
        wchar_t ch = text[cursor++];
        if (quote)
        {
            if (ch == quote)
                quote = 0;
        }
        else if (ch == L'"' || ch == L'\'')
        {
            quote = ch;
        }
        else if (ch == L'>')
        {
            break;
        }
    }
    if (cursor <= start + 2 || text[cursor - 1] != L'>' || quote)
        return false;
    if (!GetName(text + start, cursor - start) || !name.length || !ParseAttributes(text + start, cursor - start))
        return false;
    emptyText = text[cursor - 2] == L'/';
    if (emptyText)
    {
        *consumed = cursor;
        return true;
    }

    unsigned int content = cursor;
    while (cursor < length)
    {
        if (text[cursor] != L'<')
        {
            ++cursor;
            continue;
        }
        if (SkipMarkup(text, length, cursor))
            continue;
        if (cursor + 1 >= length)
            return false;
        if (text[cursor + 1] == L'/')
        {
            unsigned int end = cursor + 2;
            if (name.length > length - end || !MatchName(text + end, name.length))
                return false;
            end += name.length;
            while (end < length && IsSpace(text[end]))
                ++end;
            if (end == length || text[end] != L'>')
                return false;
            *consumed = end + 1;
            return children.count || FillTextNode(text + content, cursor - content);
        }
        XmlNode* child = new XmlNode;
        child->ownsBuffer = false;
        unsigned int used;
        if (!child->ParseXml(text + cursor, length - cursor, &used))
        {
            delete child;
            return false;
        }
        children.Add(child);
        cursor += used;
    }
    return false;
}
