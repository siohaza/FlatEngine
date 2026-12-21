#pragma once

class SerialXML;
class XmlNode;

class SolitaireOptions
{
  public:
    SolitaireOptions();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);

    unsigned int tileAppearance;
    unsigned int backgroundAppearance;
    bool randomAppearance;
    bool autoloadFromSave;
    bool showTips;
    bool firstPlay;
    bool autoSaveGameOnExit;
    bool effectiveAnimations;
    bool effectiveSound;
    bool soundEnabled;
    bool animationsEnabled;
};
