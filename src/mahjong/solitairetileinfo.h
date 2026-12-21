#pragma once
#include "../purbleplace/state.h"
#include "../runtime/oberlib/str.h"

class SerialXML;
class XmlNode;
class NodeBase;
class NodeSprite;

class SolitaireTileInfo : public IEventListener
{
  public:
    SolitaireTileInfo();
    virtual void ToXML(SerialXML* xml);
    virtual bool FromXML(SerialXML* xml, const XmlNode* node);
    virtual void HandleEvent(Event* event);
    void ResetSpritePtr();
    void UpdateAccessibility();

    int index;
    unsigned int xPos;
    unsigned int yPos;
    unsigned int zPos;
    bool m_assigned;
    bool m_playable;
    bool m_focused;
    NodeSprite* m_shadowSprite;
    NodeSprite* m_mainSprite;
    NodeSprite* m_selectSprite;
    NodeSprite* m_overSprite;
    NodeSprite* m_hintSprite;
    Str spriteName;
    int id;
    bool removed;
};
