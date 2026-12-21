#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01040a13
void ButtonTool::Cleanup()
{
    if (button)
    {
        button->DeleteSelf();
        button = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01040a2a
void IWidget::SetXmlXPos(int x)
{
    xmlX = x;
}

// FUNCTION: PURBLEPLACE 0x01040a39
void ButtonTool::HandleEvent(Event* event)
{
    if (!event || event->type != Event::ButtonClick || g_pComfyCakesGame->GetLocked())
        return;

    tool->UseTool(toolType);
    g_pComfyCakesGame->slideTime = 0.0f;
    g_pComfyCakesGame->tipManager->OnToolButtonClick(static_cast<NodeButton*>(button), toolType);
}

// FUNCTION: PURBLEPLACE 0x01040ad1
bool ButtonTool::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node)
    {
        Log(0x400001u, L"ButtonTool::Init() - Passed in a null xml pointer.");
        Cleanup();
        return false;
    }
    wchar_t destination[128];
    if (!node->GetXmlString(destination, 0x80u, L"/Button"))
    {
        Log(0x400001u, L"ButtonTool::Init() - Couldn't get the button xml filename.");
        Cleanup();
        return false;
    }
    button = NodeBase::Create(destination, parent);
    if (!button)
    {
        Log(0x400001u, L"ButtonTool::Init() - Failed to create the node button.");
        Cleanup();
        return false;
    }
    button->SetMaterial(1u);
    button->AddListener(this);
    int type = node->GetXmlInt(L"/Type", -1);
    toolType = type;
    if (type == -1)
    {
        Log(0x400001u, L"ButtonTool::Init() - Failed to get the button tool type.");
        Cleanup();
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01049a69
void IWidget::SetXmlYPos(int y)
{
    xmlY = y;
}

int IWidget::GetXmlXPos()
{
    return xmlX;
}

int IWidget::GetXmlYPos()
{
    return xmlY;
}
