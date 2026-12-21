#pragma once
#include "../runtime/oberlib/str.h"
#include "../purbleplace/containers.h"

class SerialXML;
class XmlNode;

// VTABLE: MINESWEEPER 0x01007430
class HighScore
{
  public:
    HighScore() {}
    HighScore(int score);
    ~HighScore();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);
    Str GetFormattedScore();

    int score;
    __time64_t time;
};
