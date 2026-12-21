#pragma once
#include "../purbleplace/state.h"
#include "../purbleplace/containers.h"
#include "../runtime/oberlib/str.h"
#include <wchar.h>

class Event;
class XmlNode;
class NodeBase;

class UICanvas : public IEventListener
{
  public:
    UICanvas();
    virtual ~UICanvas();
    virtual void HandleEvent(Event* event);
    virtual void CleanUp();
    virtual bool Load(const XmlNode* node, NodeBase* parent);
    virtual void LoadWidgets(const XmlNode* node, NodeBase* parent, int arrayIndex);
    virtual void Update(float elapsed);
    virtual NodeBase* GetWidget(const wchar_t* name);
    virtual NodeBase* LoadCustomWidget(const XmlNode* node, NodeBase* parent);
    const wchar_t* GetWidgetName(NodeBase* node);

    NodeBase* m_node;
    SortedListW<NodeBase*>* m_widgets;
    Array<NodeBase*> m_loadedNodes;
};
