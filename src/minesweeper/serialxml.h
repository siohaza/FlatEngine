#pragma once
#include "../runtime/oberlib/str.h"
#include "../runtime/oberlib/str_ops.h"
#include "difficulty.h"
#include "types.h"
#include "stash.h"

class XmlNode;
class HighScore;
class GameStat;

class SerialXML
{
  public:
    SerialXML();
    ~SerialXML();

    void Cleanup();
    void Reset();
    void PrintTabs();
    void WriteStartTag(const wchar_t* tag, bool newLine);
    void WriteEndTag(const wchar_t* tag, bool newLine);

    void ToXML(int value, const wchar_t* tag);
    bool FromXML(int& value, const XmlNode* node);
    void ToXML(float value, const wchar_t* tag);
    bool FromXML(float& value, const XmlNode* node);
    void ToXML(unsigned int value, const wchar_t* tag);
    bool FromXML(unsigned int& value, const XmlNode* node);
    void ToXML(bool value, const wchar_t* tag);
    bool FromXML(bool& value, const XmlNode* node);
    void ToXML(__int64 value, const wchar_t* tag);
    bool FromXML(__int64& value, const XmlNode* node);
    void ToXML(Array<Array<ETileStatus>*>* values, const wchar_t* tag);
    void ToXML(Array<Array<bool>*>* values, const wchar_t* tag);
    void ToXML(Array<GameStat*>& values, const wchar_t* tag);
    bool FromXML(Array<HighScore*>& values, const XmlNode* node);
    bool FromXML(Array<GameStat*>& values, const XmlNode* node);
    bool FromXML(Array<Array<ETileStatus>*>*& values, const XmlNode* node);
    bool FromXML(Array<Array<bool>*>*& values, const XmlNode* node);
    bool RemoveFile(const wchar_t* fileName, unsigned long csidl);
    bool FileExists(const wchar_t* fileName, unsigned long csidl);
    bool WriteFile(const wchar_t* fileName, unsigned long csidl, bool backup);
    bool ReadFile(const wchar_t* fileName, unsigned long csidl, bool remove);

    int indentLength;
    Str buffer;
    XmlNode* root;
    Stash stash;
};
