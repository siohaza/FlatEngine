#include "serializabledata.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>

extern const wchar_t xmlTrue[];
extern const wchar_t xmlFalse[];
extern const wchar_t tagArray[];

template XmlNode* SerializableData::AppendUIntArray2(XmlNode*, const wchar_t*, unsigned int (*)[5], unsigned int,
                                                     unsigned int);
template XmlNode* SerializableData::AppendUInt64Array2(XmlNode*, const wchar_t*, unsigned __int64 (*)[5], unsigned int,
                                                       unsigned int);
template bool SerializableData::FillUIntArray2(const XmlNode*, unsigned int (*)[5], unsigned int, unsigned int);
template bool SerializableData::FillUInt64Array2(const XmlNode*, unsigned __int64 (*)[5], unsigned int, unsigned int);
// FUNCTION: PURBLEPLACE 0x01048b6d
template <class Rows>
XmlNode* SerializableData::AppendUIntArray2(XmlNode* parent, const wchar_t* name, Rows values, unsigned int rows,
                                            unsigned int columns)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < rows; ++i)
    {
        if (!AppendUIntArray(node, tagArray, values[i], columns))
            return 0;
    }
    return node;
}
// FUNCTION: PURBLEPLACE 0x01048bbd
template <class Rows>
XmlNode* SerializableData::AppendUInt64Array2(XmlNode* parent, const wchar_t* name, Rows values, unsigned int rows,
                                              unsigned int columns)
{
    XmlNode* node = AppendEmptyNode(parent, name);
    if (!node)
        return 0;
    for (unsigned int i = 0; i < rows; ++i)
    {
        if (!AppendUInt64Array(node, tagArray, values[i], columns))
            return 0;
    }
    return node;
}
// FUNCTION: PURBLEPLACE 0x01048d97
template <class Rows>
bool SerializableData::FillUIntArray2(const XmlNode* node, Rows values, unsigned int rows, unsigned int columns)
{
    if (node->GetChildCount() != rows)
        return false;
    for (unsigned int i = 0; i < rows; ++i)
    {
        if (!FillUIntArray(node->GetChild(i), values[i], columns))
            return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01048de3
template <class Rows>
bool SerializableData::FillUInt64Array2(const XmlNode* node, Rows values, unsigned int rows, unsigned int columns)
{
    if (node->GetChildCount() != rows)
        return false;
    for (unsigned int i = 0; i < rows; ++i)
    {
        if (!FillUInt64Array(node->GetChild(i), values[i], columns))
            return false;
    }
    return true;
}
