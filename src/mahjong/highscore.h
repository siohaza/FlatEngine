#pragma once
#include <time.h>

class SerialXML;
class XmlNode;

class HighScore
{
  public:
    HighScore() {}
    HighScore(int scoreValue, float timeValue);
    ~HighScore();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    float time;
    int score;
    __time64_t date;
};
