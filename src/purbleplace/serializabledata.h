#pragma once
#include <stddef.h>

class XmlNode;

// VTABLE: PURBLEPLACE 0x010078c4
class SerializableData
{
  public:
    virtual bool FromXml(const XmlNode* node) = 0;
    virtual bool ToXml(XmlNode* node) = 0;
    static XmlNode* __stdcall AppendEmptyNode(XmlNode* parent, const wchar_t* name);
    static XmlNode* __stdcall AppendFloat(XmlNode* parent, const wchar_t* name, float value);
    static XmlNode* __stdcall AppendBool(XmlNode* parent, const wchar_t* name, bool value);
    static XmlNode* __stdcall AppendInt(XmlNode* parent, const wchar_t* name, int value);
    static XmlNode* __stdcall AppendUInt(XmlNode* parent, const wchar_t* name, unsigned int value);
    static XmlNode* __stdcall AppendUInt64(XmlNode* parent, const wchar_t* name, unsigned __int64 value);
    static XmlNode* __stdcall AppendWsz(XmlNode* parent, const wchar_t* name, const wchar_t* value);
    static XmlNode* __stdcall AppendIntArray(XmlNode* parent, const wchar_t* name, int* values, unsigned int count);
    static XmlNode* __stdcall AppendUIntArray(XmlNode* parent, const wchar_t* name, unsigned int* values,
                                              unsigned int count);
    static XmlNode* __stdcall AppendFloatArray(XmlNode* parent, const wchar_t* name, float* values, unsigned int count);
    static XmlNode* __stdcall AppendUInt64Array(XmlNode* parent, const wchar_t* name, unsigned __int64* values,
                                                unsigned int count);
    static bool __stdcall FillIntArray(const XmlNode* node, int* values, unsigned int count);
    static bool __stdcall FillUIntArray(const XmlNode* node, unsigned int* values, unsigned int count);
    static bool __stdcall FillUInt64Array(const XmlNode* node, unsigned __int64* values, unsigned int count);
    static bool __stdcall FillFloatArray(const XmlNode* node, float* values, unsigned int count);
    template <class Rows>
    XmlNode* AppendUIntArray2(XmlNode* parent, const wchar_t* name, Rows values, unsigned int rows,
                              unsigned int columns);
    template <class Rows>
    XmlNode* AppendUInt64Array2(XmlNode* parent, const wchar_t* name, Rows values, unsigned int rows,
                                unsigned int columns);
    template <class Rows>
    bool FillUIntArray2(const XmlNode* node, Rows values, unsigned int rows, unsigned int columns);
    template <class Rows>
    bool FillUInt64Array2(const XmlNode* node, Rows values, unsigned int rows, unsigned int columns);
};
