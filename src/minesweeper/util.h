#pragma once
#include "../runtime/oberlib/str.h"
#include "../runtime/oberlib/str_ops.h"

class XmlNode;

void __stdcall StrErr(Str message, bool fatal);
int __stdcall GetRandom(int minimum, int maximum);
unsigned int __stdcall GetRandomSeed();
void __stdcall SetRandomSeed(unsigned int seed);
extern "C" float __stdcall _floorf(float value);

class XmlUtil
{
  public:
    static Str __stdcall GetStrFromXml(const XmlNode*& node, Str path);
    static Str __stdcall GetAttrAsStr(bool required, const XmlNode* node, const wchar_t* attribute, bool* found);
};
