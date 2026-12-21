#include "uicanvas.h"
#include "../runtime/oberlib/str_ops.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/xmlnode.h"
#include "widgetloader.h"
#include "../runtime/oberlib/logging.h"

static void QueueNodeTreeForDeletion(NodeBase* node)
{
    if (!node)
        return;
    while (node->children.count > 0)
    {
        NodeBase* child = node->children.data[node->children.count - 1];
        QueueNodeTreeForDeletion(child);
    }
    if (g_pUserInterface)
    {
        g_pUserInterface->UnRegisterNodeForFocus(node);
        if (node->parent)
            node->DeleteSelf();
        else
            g_pUserInterface->AddToDeleteList(node);
    }
}

// FUNCTION: MAHJONG 0x0101b9ff
NodeBase* UICanvas::LoadCustomWidget(const XmlNode*, NodeBase*)
{
    return 0;
}

// FUNCTION: MAHJONG 0x01020a61
bool UICanvas::Load(const XmlNode* node, NodeBase* parent)
{
    if (!node)
        return false;
    if (m_node)
        return false;
    unsigned int firstChild = parent ? parent->children.count : 0;
    LoadWidgets(node, parent, -1);
    if (parent)
    {
        for (unsigned int i = firstChild; i < parent->children.count; ++i)
            m_loadedNodes.Add(parent->children.data[i]);
    }
    return true;
}
// FUNCTION: MAHJONG 0x01020a89
void UICanvas::Update(float elapsed)
{
    if (m_node)
        m_node->Update(elapsed);
}

// FUNCTION: MAHJONG 0x01020aa6
UICanvas::UICanvas() : m_node(0)
{
    m_widgets = new SortedListW<NodeBase*>(16);
}

// FUNCTION: MAHJONG 0x01020b05
void UICanvas::CleanUp()
{
    m_widgets->RemoveAll(true);
    for (unsigned int i = 0; i < m_loadedNodes.count; ++i)
        QueueNodeTreeForDeletion(m_loadedNodes.data[i]);
    m_loadedNodes.count = 0;
    m_loadedNodes.FreeExtra();
    if (m_node)
    {
        m_node->DeleteSelf();
        m_node = 0;
    }
}

// FUNCTION: MAHJONG 0x01020e0d
void UICanvas::LoadWidgets(const XmlNode* node, NodeBase* parent, int arrayIndex)
{
    if (!node || m_node)
        return;
    for (unsigned int childIndex = 0; childIndex < node->GetChildCount(); ++childIndex)
    {
        Str nodeName;
        Str attrName;
        const XmlNode* child = node->GetChild(childIndex);
        wchar_t nameBuffer[70];
        child->GetNodeName(nameBuffer, 0x40u);
        nodeName = nameBuffer;
        wchar_t* attr = child->XPathAttributeSearchSingle(L"/@Name");
        if (attr)
        {
            attrName = attr;
            delete[] attr;
        }
        if (attrName.length && arrayIndex >= 0)
        {
            Str numberedName;
            numberedName.Format(L"%s%d", attrName.text, arrayIndex);
            attrName = numberedName;
        }

        NodeBase* widget = LoadCustomWidget(child, parent);
        if (wcsncmp(nodeName.text, L"Container", 9) == 0 && !widget)
        {
            widget = WidgetLoader::LoadEmptyNode(child, parent, this);
        }
        else if (wcsncmp(nodeName.text, L"Array", 5) == 0 && !widget)
        {
            widget = WidgetLoader::LoadEmptyNode(child, parent, 0);
            int count1 = child->GetXmlInt(L"/Num", 1);
            int xStep1 = child->GetXmlInt(L"/XStep", 0);
            int yStep1 = child->GetXmlInt(L"/YStep", 0);
            int count2 = child->GetXmlInt(L"/Num2", 0);
            int xStep2 = child->GetXmlInt(L"/XStep2", 0);
            int yStep2 = child->GetXmlInt(L"/YStep2", 0);
            int count3 = child->GetXmlInt(L"/Num3", 0);
            int xStep3 = child->GetXmlInt(L"/XStep3", 0);
            int yStep3 = child->GetXmlInt(L"/YStep3", 0);
            int x = 0;
            int y = 0;
            unsigned int arrayIndex = 0;
            if (count1)
            {
                do
                {
                    if (childIndex)
                    {
                        x += xStep1;
                        y += yStep1;
                    }
                    NodeBase* base = NodeBase::CreateFromType(L"Base", widget, true);
                    base->SetPosition(x, base->y);
                    base->SetPosition(base->x, y);
                    base->Update(0.0f);
                    LoadWidgets(child, base, arrayIndex++);
                } while (arrayIndex < static_cast<unsigned int>(count1));
            }
            if (count2)
            {
                int remaining = count2;
                do
                {
                    x += xStep2;
                    y += yStep2;
                    NodeBase* base = NodeBase::CreateFromType(L"Base", widget, true);
                    base->SetPosition(x, base->y);
                    base->SetPosition(base->x, y);
                    base->Update(0.0f);
                    LoadWidgets(child, base, arrayIndex++);
                } while (--remaining);
            }
            if (count3)
            {
                int remaining = count3;
                do
                {
                    x += xStep3;
                    y += yStep3;
                    NodeBase* base = NodeBase::CreateFromType(L"Base", widget, true);
                    base->SetPosition(x, base->y);
                    base->SetPosition(base->x, y);
                    base->Update(0.0f);
                    LoadWidgets(child, base, arrayIndex++);
                } while (--remaining);
            }
        }
        else if (wcsncmp(nodeName.text, L"Image", 5) == 0 && !widget)
        {
            widget = WidgetLoader::LoadSprite(child, parent, this, false);
            static_cast<NodeSprite*>(widget)->ForceLoadResources(true);
        }
        else if (wcsncmp(nodeName.text, L"Button", 6) == 0 && !widget)
        {
            widget = WidgetLoader::LoadButton(child, parent, this);
        }
        else if (wcsncmp(nodeName.text, L"Label", 5) == 0 && !widget)
        {
            widget = WidgetLoader::LoadLabel(child, parent, this);
        }

        if (attrName.length && !m_widgets->Contains(attrName.text))
        {
            m_widgets->Add(attrName.text, widget);
        }
        if (widget)
            LoadWidgets(child, widget, arrayIndex);
    }
}

// FUNCTION: MAHJONG 0x01021391
NodeBase* UICanvas::GetWidget(const wchar_t* name)
{
    if (m_widgets->Contains(name) == 1)
        return m_widgets->At(name);
    return 0;
}

// FUNCTION: MAHJONG 0x010213bc
const wchar_t* UICanvas::GetWidgetName(NodeBase* node)
{
    for (unsigned int i = 0; i < m_widgets->count; ++i)
    {
        if (m_widgets->values[i] == node)
            return m_widgets->keys[i];
    }
    return 0;
}

// FUNCTION: MAHJONG 0x010213e9
UICanvas::~UICanvas()
{
    CleanUp();
    delete m_widgets;
}

void UICanvas::HandleEvent(Event*) {}
