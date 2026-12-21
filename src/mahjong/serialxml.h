#pragma once
#include "../runtime/oberlib/str.h"
#include "stash.h"
#include "../purbleplace/containers.h"

class XmlNode;
class HighScore;
class GameStat;
class SolitaireTileInfo;

#undef MAHJONG_SERIALXML_CLASS

class SerialXML
{
  public:
    SerialXML();
    virtual ~SerialXML();
    void Reset();
    void PrintTabs();
    void WriteStartTag(const wchar_t* tag, bool newLine);
    void WriteEndTag(const wchar_t* tag, bool newLine);
    void WriteStr(const wchar_t* text);
    void WriteInt(int value);
    void ToXML(float value, const wchar_t* tag);
    void ToXML(unsigned int value, const wchar_t* tag);
    void ToXML(__int64 value, const wchar_t* tag);
    void ToXML(bool value, const wchar_t* tag);
    void ToXML(Array<HighScore*>& values, const wchar_t* tag);
    void ToXML(Array<GameStat*>& values, const wchar_t* tag);
    void ToXML(Array<SolitaireTileInfo*>& values, const wchar_t* tag);
    void ToXML(Str& value, const wchar_t* tag);
    bool FromXML(unsigned int& value, const XmlNode* node);
    bool FromXML(int& value, const XmlNode* node);
    bool FromXML(__int64& value, const XmlNode* node);
    bool FromXML(float& value, const XmlNode* node);
    bool FromXML(bool& value, const XmlNode* node);
    bool FromXML(Str& value, const XmlNode* node);
    bool FromXML(Array<HighScore*>& values, const XmlNode* node);
    bool FromXML(Array<GameStat*>& values, const XmlNode* node);
    bool FromXML(Array<SolitaireTileInfo*>& values, const XmlNode* node);
    bool RemoveFile(const wchar_t* fileName, unsigned long csidl);
    bool FileExists(const wchar_t* fileName, unsigned long csidl);
    bool ReadFile(const wchar_t* fileName, unsigned long csidl);
    bool WriteFile(const wchar_t* fileName, unsigned long csidl, bool backup);

    Stash stash;
    int indentLength;
    Str buffer;
    XmlNode* root;
};
