#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01049508
ConveyorBelt* __stdcall ComfyCakesUILoader::LoadConveyorBelt(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTip() - Couldn't get the belt description.");
        return 0;
    }
    ConveyorBelt* belt = new ConveyorBelt();
    if (!belt)
        return 0;
    if (!belt->Init(desc, parent))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadConveyorBelt() - Couldn't init the belt.");
        delete belt;
        return 0;
    }
    if (!PurblePlaceUILoader::SetWidgetPos(node, static_cast<IWidget*>(belt)))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadConveyorBelt() - Couldn't get the belt pos.");
        delete belt;
        return 0;
    }
    return belt;
}
// FUNCTION: PURBLEPLACE 0x010495a9
Tool* __stdcall ComfyCakesUILoader::LoadTool(const XmlNode* node, NodeBase* parent)
{
    if (!node)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - null input xml.");
        return 0;
    }
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - Couldn't get the tool description.");
        return 0;
    }
    wchar_t* name = node->XPathAttributeSearchSingle(L"/@Name");
    if (!name)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - Failed to get the tool name.");
        return 0;
    }
    Tool* tool = 0;
    if (!wcscmp(name, L"CakePanTool"))
        tool = new ToolPan();
    else if (!wcscmp(name, L"BatterTool"))
        tool = new ToolBatter();
    else if (!wcscmp(name, L"FillingTool"))
        tool = new ToolFilling();
    else if (!wcscmp(name, L"IcingTool"))
        tool = new ToolIcing();
    else if (!wcscmp(name, L"DecorationTool"))
        tool = new ToolDecoration();
    else if (!wcscmp(name, L"FinalTouchTool"))
        tool = new ToolFinalTouch();
    else
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - Didn't recognize the tool type: %s", name);
        delete[] name;
        return 0;
    }
    delete[] name;
    if (!tool->Init(desc, parent))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - Couldn't init the tool.");
        delete tool;
        return 0;
    }
    if (!PurblePlaceUILoader::SetWidgetPos(node, static_cast<IWidget*>(tool)))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadTool() - Couldn't get the tool pos.");
        delete tool;
        return 0;
    }
    return tool;
}

// FUNCTION: PURBLEPLACE 0x01049890
ButtonTool* __stdcall ComfyCakesUILoader::LoadButtonTool(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadButtonTool() - Couldn't get the button description.");
        return 0;
    }
    ButtonTool* tool = new ButtonTool();
    if (!tool)
        return 0;
    if (!tool->Init(desc, parent))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadButtonTool() - Couldn't initialize the button.");
        delete tool;
        return 0;
    }
    if (!PurblePlaceUILoader::SetNodePos(node, tool->button))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadButtonTool() - Couldn't set the button pos.");
        delete tool;
        return 0;
    }
    return tool;
}
// FUNCTION: PURBLEPLACE 0x01049937
CakeScreen* __stdcall ComfyCakesUILoader::LoadCakeScreen(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadCakeScreen() - Couldn't get the cake screen desc.");
        return 0;
    }
    CakeScreen* screen = new CakeScreen();
    if (!screen)
        return 0;
    if (!screen->Init(desc, parent))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadCakeScreen() - Couldn't initialize the cake screen.");
        delete screen;
        return 0;
    }
    NodeBase* container = screen->container;
    if (!PurblePlaceUILoader::SetNodePos(node, container))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadCakeScreen() - Couldn't set the screen pos.");
        delete screen;
        return 0;
    }
    return screen;
}

// FUNCTION: PURBLEPLACE 0x010499de
PurbleChef* __stdcall ComfyCakesUILoader::LoadPurbleChef(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadPurbleChef() - Couldn't get the purble chef desc.");
        return 0;
    }
    PurbleChef* chef = new PurbleChef();
    if (!chef)
        chef = 0;
    if (!chef->Init(desc, parent))
    {
        Log(0x400001u, L"ComfyCakesUILoader::LoadPurbleChef() - Couldn't initialize the purble chef.");
        if (chef)
            delete chef;
        return 0;
    }
    return chef;
}
