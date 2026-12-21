#include "serializabledata.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>

extern const wchar_t xmlTrue[];
extern const wchar_t xmlFalse[];

XmlNode* __stdcall SerializableData::AppendEmptyNode(XmlNode* parent, const wchar_t* name)
{
    if (!name || !parent)
        return 0;
    XmlNode* node = new XmlNode;
    node->SetNodeName(name);
    parent->InsertNode(node, -1);
    return node;
}

// GLOBAL: PURBLEPLACE 0x010bb920
static wchar_t floatBuffer[256];

// GLOBAL: PURBLEPLACE 0x01038bc4
extern const wchar_t formatFloat[] = L"%f";

XmlNode* __stdcall SerializableData::AppendFloat(XmlNode* parent, const wchar_t* name, float value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    swprintf_s(floatBuffer, 256, formatFloat, value);
    node->SetNodeValue(floatBuffer);
    return node;
}

XmlNode* __stdcall SerializableData::AppendBool(XmlNode* parent, const wchar_t* name, bool value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    node->SetNodeValue(value == true ? xmlTrue : xmlFalse);
    return node;
}

// GLOBAL: PURBLEPLACE 0x010bbb20
static wchar_t intBuffer[256];

// GLOBAL: PURBLEPLACE 0x01022824
extern const wchar_t formatInt[] = L"%d";

XmlNode* __stdcall SerializableData::AppendInt(XmlNode* parent, const wchar_t* name, int value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    swprintf_s(intBuffer, 256, formatInt, value);
    node->SetNodeValue(intBuffer);
    return node;
}

// GLOBAL: PURBLEPLACE 0x010bbd20
static wchar_t uintBuffer[256];

// GLOBAL: PURBLEPLACE 0x01038bcc
extern const wchar_t formatUInt[] = L"%u";

XmlNode* __stdcall SerializableData::AppendUInt(XmlNode* parent, const wchar_t* name, unsigned int value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    swprintf_s(uintBuffer, 256, formatUInt, value);
    node->SetNodeValue(uintBuffer);
    return node;
}

// GLOBAL: PURBLEPLACE 0x010bbf20
static wchar_t uint64Buffer[256];

// GLOBAL: PURBLEPLACE 0x01038bd4
extern const wchar_t formatUInt64[] = L"%I64u";

XmlNode* __stdcall SerializableData::AppendUInt64(XmlNode* parent, const wchar_t* name, unsigned __int64 value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    swprintf_s(uint64Buffer, 256, formatUInt64, value);
    node->SetNodeValue(uint64Buffer);
    return node;
}

XmlNode* __stdcall SerializableData::AppendWsz(XmlNode* parent, const wchar_t* name, const wchar_t* value)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    node->SetNodeValue(value);
    return node;
}

// GLOBAL: PURBLEPLACE 0x0101e750
extern const wchar_t tagInt[] = L"Int";

XmlNode* __stdcall SerializableData::AppendIntArray(XmlNode* parent, const wchar_t* name, int* values,
                                                    unsigned int count)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!AppendInt(node, tagInt, values[i]))
            return 0;
    }
    return node;
}

// GLOBAL: PURBLEPLACE 0x01038be0
extern const wchar_t tagUInt[] = L"UInt";

XmlNode* __stdcall SerializableData::AppendUIntArray(XmlNode* parent, const wchar_t* name, unsigned int* values,
                                                     unsigned int count)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!AppendUInt(node, tagUInt, values[i]))
            return 0;
    }
    return node;
}

// GLOBAL: PURBLEPLACE 0x01038bec
extern const wchar_t tagFloat[] = L"Float";

XmlNode* __stdcall SerializableData::AppendFloatArray(XmlNode* parent, const wchar_t* name, float* values,
                                                      unsigned int count)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!AppendFloat(node, tagFloat, values[i]))
            return 0;
    }
    return node;
}

// GLOBAL: PURBLEPLACE 0x01038bf8
extern const wchar_t tagUInt64[] = L"UInt64";

// GLOBAL: PURBLEPLACE 0x01014a48
extern const wchar_t tagArray[] = L"Array";

XmlNode* __stdcall SerializableData::AppendUInt64Array(XmlNode* parent, const wchar_t* name, unsigned __int64* values,
                                                       unsigned int count)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!AppendUInt64(node, tagUInt64, values[i]))
            return 0;
    }
    return node;
}

// GLOBAL: PURBLEPLACE 0x010bc120
static wchar_t intText[256];

bool __stdcall SerializableData::FillIntArray(const XmlNode* node, int* values, unsigned int count)
{
    if (node->GetChildCount() != count)
        return false;
    for (unsigned int i = 0; i < count && i < 256; ++i)
    {
        if (!node->GetChild(i)->GetNodeValue(intText, 256))
            return false;
        values[i] = wcstol(intText, 0, 10);
    }
    return true;
}

// GLOBAL: PURBLEPLACE 0x010bc320
static wchar_t uintText[256];

bool __stdcall SerializableData::FillUIntArray(const XmlNode* node, unsigned int* values, unsigned int count)
{
    if (node->GetChildCount() != count)
        return false;
    for (unsigned int i = 0; i < count && i < 256; ++i)
    {
        if (!node->GetChild(i)->GetNodeValue(uintText, 256))
            return false;
        values[i] = wcstol(uintText, 0, 10);
    }
    return true;
}

// GLOBAL: PURBLEPLACE 0x010bc520
static wchar_t uint64Text[256];

bool __stdcall SerializableData::FillUInt64Array(const XmlNode* node, unsigned __int64* values, unsigned int count)
{
    if (node->GetChildCount() != count)
        return false;
    for (unsigned int i = 0; i < count && i < 256; ++i)
    {
        if (!node->GetChild(i)->GetNodeValue(uint64Text, 256))
            return false;
        values[i] = _wcstoui64(uint64Text, 0, 10);
    }
    return true;
}

// GLOBAL: PURBLEPLACE 0x010bc720
static wchar_t floatText[256];

bool __stdcall SerializableData::FillFloatArray(const XmlNode* node, float* values, unsigned int count)
{
    if (node->GetChildCount() != count)
        return false;
    for (unsigned int i = 0; i < count && i < 256; ++i)
    {
        if (!node->GetChild(i)->GetNodeValue(floatText, 256))
            return false;
        values[i] = static_cast<float>(wcstod(floatText, 0));
    }
    return true;
}
