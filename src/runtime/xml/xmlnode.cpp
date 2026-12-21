#include "xmlnode.h"
#include <wchar.h>
#include <string.h>

void XmlNode::XmlString::Cleanup()
{
    if (allocated)
    {
        delete[] text;
        text = 0;
    }
}

XmlNode::XmlString::~XmlString()
{
    Cleanup();
}

bool XmlNode::FillTextNode(wchar_t* text, unsigned int length)
{
    unsigned int start = -1;
    emptyText = true;
    for (unsigned int i = 0; i < length; ++i)
    {
        if (text[i] != L' ' && text[i] != L'\n' && text[i] != L'\r')
        {
            emptyText = false;
            start = i;
            break;
        }
    }
    if (emptyText)
        return true;
    for (unsigned int end = length - 1; end < length; --end)
    {
        if (text[end] != L' ' && text[end] != L'\n' && text[end] != L'\r')
        {
            value.text = &text[start];
            value.length = end - start + 1;
            return true;
        }
    }
    return false;
}

unsigned int XmlNode::GetCloseLength(wchar_t* text, unsigned int length)
{
    for (unsigned int i = 0; i < length; ++i)
    {
        if (text[i] == L'>')
            return i + 2;
    }
    return -1;
}

bool XmlNode::GetName(wchar_t* text, unsigned int length)
{
    unsigned int start = 0;
    for (unsigned int i = 0; i < length; ++i)
    {
        if (text[i] != L' ' && text[i] != L'<')
        {
            start = i;
            break;
        }
    }
    if (!start)
        return false;
    for (unsigned int end = start; end < length; ++end)
    {
        if (text[end] == L' ' || text[end] == L'>' || text[end] == L'/')
        {
            name.text = &text[start];
            name.length = end - start;
            return true;
        }
    }
    return false;
}

bool XmlNode::GetNodeName(wchar_t* out, unsigned int size) const
{
    if (size < name.length + 1)
        return false;
    if (wcsncpy_s(out, size, name.text, name.length))
        return false;
    return true;
}

bool XmlNode::GetNodeValue(wchar_t* out, unsigned int size) const
{
    if (size > 0)
        *out = 0;
    if (!value.text)
        return false;
    if (size < value.length + 1)
        return false;
    if (wcsncpy_s(out, size, value.text, value.length))
        return false;
    return true;
}

bool XmlNode::MatchName(const wchar_t* text, unsigned int length) const
{
    if (name.length != length)
        return false;
    return wcsncmp(text, name.text, name.length) == 0;
}

#pragma intrinsic(wcslen)

void XmlNode::SetNodeName(const wchar_t* text)
{
    if (name.allocated)
        delete[] name.text;
    unsigned int length = wcslen(text);
    name.text = new wchar_t[length + 1];
    if (name.text)
    {
        name.length = length;
        name.allocated = true;
        wcscpy_s(name.text, length + 1, text);
    }
}

const XmlNode* XmlNode::XPathElementSearchSingle(const wchar_t* path) const
{
    unsigned int length = 0;
    unsigned int split = 0;
    while (path[length])
    {
        if (length > 0 && !split && path[length] == L'/')
            split = length;
        ++length;
    }
    if (!length || path[0] != L'/')
        return 0;
    if (length == 1)
        return this;
    if (length > 1 && path[1] == L'@')
        return 0;
    if (!split)
        split = length;
    for (unsigned int i = 0; i < children.count; ++i)
    {
        XmlNode** child = &children.data[i];
        if ((*child)->MatchName(path + 1, split - 1) == true)
        {
            if (split == length)
                return children.data[i];
            return children.data[i]->XPathElementSearchSingle(path + split);
        }
    }
    return 0;
}

int XmlNode::GetXmlInt(const wchar_t* path, int fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    if (!node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    fallback = wcstol(node->value.text, 0, 10);
    node->value.text[node->value.length] = saved;
    return fallback;
}

unsigned int XmlNode::GetXmlUInt(const wchar_t* path, unsigned int fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    if (!node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    fallback = wcstoul(node->value.text, 0, 0);
    node->value.text[node->value.length] = saved;
    return fallback;
}

unsigned __int64 XmlNode::GetXmlUInt64(const wchar_t* path, unsigned __int64 fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node || !node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    fallback = _wcstoui64(node->value.text, 0, 10);
    node->value.text[node->value.length] = saved;
    return fallback;
}

float XmlNode::GetXmlFloat(const wchar_t* path, float fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    if (!node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    fallback = static_cast<float>(wcstod(node->value.text, 0));
    node->value.text[node->value.length] = saved;
    return fallback;
}

unsigned int XmlNode::GetXmlHex(const wchar_t* path, unsigned int fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    if (!node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    fallback = wcstoul(node->value.text, 0, 16);
    node->value.text[node->value.length] = saved;
    return fallback;
}

// GLOBAL: PURBLEPLACE 0x01027b2c
extern const wchar_t xmlTrue[] = L"true";

// GLOBAL: PURBLEPLACE 0x01027b20
extern const wchar_t xmlFalse[] = L"false";

bool XmlNode::GetXmlBool(const wchar_t* path, bool fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    if (!node->value.text)
        return fallback;
    wchar_t saved = node->value.text[node->value.length];
    node->value.text[node->value.length] = 0;
    bool result;
    if (!_wcsicmp(node->value.text, xmlTrue))
        result = true;
    else if (!_wcsicmp(node->value.text, xmlFalse))
        result = false;
    else
        result = fallback;
    node->value.text[node->value.length] = saved;
    return result;
}

bool XmlNode::GetXmlString(wchar_t* out, unsigned int size, const wchar_t* path) const
{
    memset(out, 0, size * sizeof(wchar_t));
    const XmlNode* node = XPathElementSearchSingle(path);
    if (node)
        return node->GetNodeValue(out, size);
    return false;
}

bool XmlNode::MatchName(const wchar_t* text) const
{
    return MatchName(text, wcslen(text));
}

void XmlNode::SetNodeValue(const wchar_t* text)
{
    if (children.count > 0)
        return;
    if (value.allocated)
        delete[] value.text;
    unsigned int length = wcslen(text);
    value.text = new wchar_t[length + 1];
    if (value.text)
    {
        value.length = length;
        value.allocated = true;
        wcscpy_s(value.text, length + 1, text);
        emptyText = false;
    }
}

bool XmlNode::InsertNode(XmlNode* child, unsigned int index)
{
    if (!child->ownsBuffer)
        return false;
    if (value.text)
        return false;
    if (index > children.count)
        index = children.count;
    children.Insert(index, child);
    emptyText = false;
    return true;
}

#pragma intrinsic(memset)

XmlNode::XmlNode()
{
    buffer = 0;
    bufferLength = 0;
    ownsBuffer = true;
    memset(&name, 0, sizeof(name));
    memset(&value, 0, sizeof(value));
    emptyText = true;
    memset(&source, 0, sizeof(source));
}

void XmlNode::Clear()
{
    if (ownsBuffer)
    {
        delete[] buffer;
        buffer = 0;
        bufferLength = 0;
        ownsBuffer = false;
    }
    for (unsigned int i = 0; i < children.count; ++i)
    {
        XmlNode* child = children.data[i];
        if (child)
        {
            child->XmlNode::~XmlNode();
            ::operator delete(child);
        }
    }
    children.RemoveAll();
    for (unsigned int i = 0; i < attributes.count; ++i)
        delete attributes.values[i];
    attributes.RemoveAll(false);
}

XmlNode::~XmlNode()
{
    Clear();
}

const XmlNode** XmlNode::XPathElementSearch(const wchar_t* path, unsigned int* count) const
{
    const XmlNode* current = this;
    for (;;)
    {
        *count = 0;
        unsigned int length = 0;
        unsigned int split = 0;
        if (!*path)
            return 0;
        while (path[length])
        {
            if (length > 0 && !split && path[length] == L'/')
                split = length;
            ++length;
        }
        if (!length || path[0] != L'/')
            return 0;
        if (length == 1)
        {
            const XmlNode** result = new const XmlNode*[1];
            *result = current;
            *count = 1;
            return result;
        }
        if (path[1] == L'@')
            return 0;
        if (!split)
            split = length;
        Array<XmlNode*> matches(16);
        bool recursed = false;
        for (unsigned int i = 0; i < current->children.count; ++i)
        {
            XmlNode* child = current->children.data[i];
            if (child->MatchName(path + 1, split - 1))
            {
                if (split != length)
                {
                    path += split;
                    current = child;
                    recursed = true;
                    break;
                }
                matches.Add(child);
            }
        }
        if (recursed)
            continue;
        *count = matches.count;
        if (!matches.count)
            return 0;
        const XmlNode** result = new const XmlNode*[matches.count];
        memcpy(result, matches.data, sizeof(*result) * matches.count);
        return result;
    }
}

wchar_t* XmlNode::GetNodeName() const
{
    if (name.length > 0x03ffffffu)
        return 0;
    wchar_t* copy = new wchar_t[name.length + 1];
    if (!copy)
        return 0;
    wcsncpy_s(copy, name.length + 1, name.text, name.length);
    return copy;
}

wchar_t* XmlNode::GetXmlStringAlloc(const wchar_t* path) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node || !node->value.text)
        return 0;
    unsigned int size = node->value.length + 1;
    wchar_t* result = new wchar_t[size];
    node->GetNodeValue(result, size);
    return result;
}

wchar_t* XmlNode::GetNodeValue() const
{
    if (!value.text)
        return 0;
    unsigned int size = value.length + 1;
    wchar_t* result = new wchar_t[size];
    if (result)
        GetNodeValue(result, size);
    return result;
}

struct XmlWideBuilder
{
    XmlWideBuilder() : data(0), count(0), capacity(0) {}
    ~XmlWideBuilder()
    {
        delete[] data;
    }
    void Ensure(unsigned int extra)
    {
        unsigned int needed = count + extra + 1;
        if (needed <= capacity)
            return;
        unsigned int newCapacity = capacity ? capacity : 128;
        while (newCapacity < needed)
            newCapacity *= 2;
        wchar_t* grown = new wchar_t[newCapacity];
        if (!grown)
            return;
        for (unsigned int i = 0; i < count; ++i)
            grown[i] = data[i];
        delete[] data;
        data = grown;
        capacity = newCapacity;
    }
    void Add(wchar_t ch)
    {
        Ensure(1);
        if (data)
            data[count++] = ch;
    }
    void Append(const wchar_t* text, unsigned int length)
    {
        if (!text)
            return;
        Ensure(length);
        if (!data)
            return;
        for (unsigned int i = 0; i < length; ++i)
            data[count++] = text[i];
    }
    wchar_t* data;
    unsigned int count;
    unsigned int capacity;
};

__declspec(noinline) void XmlNode::PrintToString(wchar_t** outText, unsigned int* outLength)
{
    if (outText)
        *outText = 0;
    if (outLength)
        *outLength = 0;
    if (!name.text || !name.length)
        return;
    XmlWideBuilder result;
    result.Add(L'<');
    result.Append(name.text, name.length);
    for (unsigned int i = 0; i < attributes.count; ++i)
    {
        const wchar_t* key = attributes.keys[i];
        XmlString* attribute = attributes.values[i];
        result.Add(L' ');
        result.Append(key, static_cast<unsigned int>(wcslen(key)));
        result.Add(L'=');
        result.Add(L'"');
        if (attribute && attribute->text)
            result.Append(attribute->text, attribute->length);
        result.Add(L'"');
    }
    if (children.count == 0 && (!value.text || value.length == 0))
    {
        result.Add(L'/');
        result.Add(L'>');
    }
    else
    {
        result.Add(L'>');
        if (children.count > 0)
        {
            for (unsigned int i = 0; i < children.count; ++i)
            {
                wchar_t* childText = 0;
                unsigned int childLength = 0;
                children.data[i]->PrintToString(&childText, &childLength);
                if (childText)
                {
                    result.Append(childText, childLength);
                    delete[] childText;
                }
            }
        }
        else if (value.text)
        {
            result.Append(value.text, value.length);
        }
        result.Add(L'<');
        result.Add(L'/');
        result.Append(name.text, name.length);
        result.Add(L'>');
    }
    wchar_t* text = new wchar_t[result.count + 1];
    if (!text)
        return;
    for (unsigned int i = 0; i < result.count; ++i)
        text[i] = result.data[i];
    text[result.count] = 0;
    if (outText)
        *outText = text;
    else
        delete[] text;
    if (outLength)
        *outLength = result.count;
}

Str XmlNode::GetXmlStr(const wchar_t* path, Str fallback) const
{
    const XmlNode* node = XPathElementSearchSingle(path);
    if (!node)
        return fallback;
    wchar_t* value = node->GetNodeValue();
    Str result = value ? Str(value) : Str();
    delete[] value;
    return result;
}
