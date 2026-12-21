#pragma once
#include <wchar.h>
#include "../purbleplace/nodebase.h"

class XmlNode;
class NodeButton;
class NodeLabel;
class IEventListener;

class WidgetLoader
{
  public:
    static NodeBase* __stdcall LoadEmptyNode(const XmlNode* node, NodeBase* parent, IEventListener* listener);
    static NodeSprite* __stdcall LoadSprite(const XmlNode* node, NodeBase* parent, IEventListener* listener,
                                            bool forceClickable);
    static NodeButton* __stdcall LoadButton(const XmlNode* node, NodeBase* parent, IEventListener* listener);
    static NodeLabel* __stdcall LoadLabel(const XmlNode* node, NodeBase* parent, IEventListener* listener);
};
