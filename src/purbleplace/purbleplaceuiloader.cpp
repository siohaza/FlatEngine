#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010566b4
NodeSprite* __stdcall PurblePlaceUILoader::LoadBackground(const XmlNode* node, NodeBase* parent)
{
    wchar_t destination[128];
    if (!node)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadBackground() - Null xml node.");
        return 0;
    }
    if (!node->GetNodeValue(destination, 0x80u))
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadBackground() - Failed to get the background filename.");
        return 0;
    }
    NodeSprite* result = static_cast<NodeSprite*>(NodeBase::Create(destination, parent));
    if (result)
        return result;
    Log(0x10001u, L"PurblePlaceUILoader::LoadBackground() - Failed to load the background.");
    return 0;
}
// FUNCTION: PURBLEPLACE 0x0105672a
bool __stdcall PurblePlaceUILoader::SetWidgetPos(const XmlNode* node, IWidget* widget)
{
    if (!node)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetWidgetPos() - Null xml node.");
        return false;
    }
    if (!widget)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetWidgetPos() - Passed in a null widget.");
        return false;
    }
    int x = node->GetXmlInt(L"/X", -954380);
    if (x == -954380)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetWidgetPos() - Couldn't get the widget x location.");
        return false;
    }
    int y = node->GetXmlInt(L"/Y", -954380);
    if (y == -954380)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetWidgetPos() - Couldn't get the widget y location.");
        return false;
    }
    widget->SetXPos(x);
    widget->SetYPos(y);
    widget->SetXmlXPos(x);
    widget->SetXmlYPos(y);
    return true;
}

// FUNCTION: PURBLEPLACE 0x010567f3
bool __stdcall PurblePlaceUILoader::SetNodePos(const XmlNode* node, NodeBase* target)
{
    if (!node)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetNodePos() - Null xml node.");
        return false;
    }
    if (!target)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetNodePos() - Passed in a null NodeBase.");
        return false;
    }
    int x = node->GetXmlInt(L"/X", -954380);
    if (x == -954380)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetNodePos() - Couldn't get the node x location.");
        return false;
    }
    int y = node->GetXmlInt(L"/Y", -954380);
    if (y == -954380)
    {
        Log(0x10001u, L"PurblePlaceUILoader::SetNodePos() - Couldn't get the node y location.");
        return false;
    }
    target->SetPosition(x, target->y);
    target->SetPosition(target->x, y);
    return true;
}

// FUNCTION: PURBLEPLACE 0x010568ae
void __stdcall PurblePlaceUILoader::SetNodeMaterial(const XmlNode* node, NodeBase* target)
{
    wchar_t text[16];
    memset(text, 0, sizeof(text));
    unsigned int material = 0;
    if (node->GetXmlString(text, 0x10, L"/Material") == true)
    {
        if (!wcsncmp(text, L"alpha", 0x10))
        {
            target->SetMaterial(1u);
            return;
        }
        if (!wcsncmp(text, L"additive", 0x10))
            material = 2;
    }
    target->SetMaterial(material);
}
// FUNCTION: PURBLEPLACE 0x0105694d
const XmlNode* __stdcall PurblePlaceUILoader::GetDescNode(const XmlNode* node)
{
    const XmlNode* result = node->XPathElementSearchSingle(ConUI::pathDesc);
    if (result)
    {
        if (result->GetChildCount())
            return result;
        wchar_t destination[128];
        if (result->GetNodeValue(destination, 0x80))
        {
            result = g_pXmlManager->GetXml(destination);
            if (result)
                return result;
            Log(0x10001u, L"PurblePlaceUILoader::GetDescNode() - Couldn't load the description file.");
        }
        else
        {
            Log(0x10001u, L"PurblePlaceUILoader::GetDescNode() - Couldn't get the description filename.");
        }
    }
    else
    {
        Log(0x10001u, L"PurblePlaceUILoader::GetDescNode() - Couldn't find the description node.");
    }
    return 0;
}

// FUNCTION: PURBLEPLACE 0x010569d5
NodeLabel* __stdcall PurblePlaceUILoader::LoadLabel(const XmlNode* node, NodeBase* parent)
{
    int xmlX = node->GetXmlInt(L"/X", 0);
    int xmlY = node->GetXmlInt(L"/Y", 0);
    const XmlNode* desc = GetDescNode(node);
    if (!desc)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadLabel() - Couldn't get the Label description.");
        return 0;
    }
    unsigned int width = node->GetXmlUInt(L"/W", 0x64u);
    unsigned int height = node->GetXmlUInt(L"/H", 0x64u);
    int justify = desc->GetXmlInt(L"/Justify", 2);
    unsigned int color = desc->GetXmlHex(L"/Color", 0xFFFFFFFFu);
    wchar_t* text = desc->GetXmlStringAlloc(L"/Text");
    wchar_t fontName[128] = L"Arial";
    if (desc->GetXmlString(fontName, 0x80u, L"/FontName") == true)
    {
        wchar_t* localized = LocalizeMessage(fontName);
        if (localized)
        {
            wcsncpy_s(fontName, 0x80u, localized, wcslen(localized));
            LocalFree(localized);
        }
    }
    int fontSize = 14;
    wchar_t sizeText[64];
    if (desc->GetXmlString(sizeText, 0x40u, L"/FontSize") == true)
    {
        wchar_t* localized = LocalizeMessage(sizeText);
        if (localized)
        {
            fontSize = static_cast<int>(wcstol(localized, 0, 10));
            LocalFree(localized);
        }
    }
    unsigned int font = 0;
    g_pTextRenderer->CreateDXFont(&font, static_cast<unsigned int>(fontSize), fontName, false, false, false);
    NodeLabel* label = static_cast<NodeLabel*>(NodeBase::CreateFromType(L"Label", parent, true));
    if (!label)
        return 0;
    SetNodeMaterial(desc, static_cast<NodeBase*>(label));
    (static_cast<NodeSprite*>(label))->SetColor(color);
    (static_cast<NodeSprite*>(label))->SetAlpha(static_cast<int>(color >> 24));
    label->SetPosition(xmlX, label->y);
    label->SetPosition(label->x, xmlY);
    label->SetSize(width, label->height);
    label->SetSize(label->width, height);
    label->SetFont(font);
    label->SetJustify(justify);
    label->Update(0.0f);
    label->SetVisible(desc->GetXmlBool(L"/Visible", true));
    if (text)
    {
        label->SetText(text, static_cast<unsigned int>(wcslen(text)) + 1);
        delete[] text;
    }
    return label;
}

// FUNCTION: PURBLEPLACE 0x01056cbe
NodeSprite* __stdcall PurblePlaceUILoader::LoadGraphic(const XmlNode* node, NodeBase* parent, const wchar_t* path)
{
    int xmlX = node->GetXmlInt(L"/X", 0);
    int xmlY = node->GetXmlInt(L"/Y", 0);
    const XmlNode* desc = GetDescNode(node);
    if (!desc)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadGraphic() - Couldn't get the Label description.");
        return 0;
    }
    const wchar_t* spritePath = path;
    if (!path)
        spritePath = ConUI::pathSprite;
    wchar_t destination[128];
    if (!desc->GetXmlString(destination, 0x80, spritePath))
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadGraphic() - Couldn't get the sprite name.");
        return 0;
    }
    NodeSprite* sprite = static_cast<NodeSprite*>(NodeBase::Create(destination, parent));
    if (!sprite)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadGraphic() - Couldn't load the sprite: %s.", destination);
        return 0;
    }
    SetNodeMaterial(desc, sprite);
    int fps = desc->GetXmlInt(L"/FPS", 0);
    bool looping = desc->GetXmlBool(L"/Looping", true);
    unsigned int animIndex = desc->GetXmlUInt(L"/AnimIdx", 0);
    unsigned int frameIndex = desc->GetXmlUInt(L"/FrameIdx", 0);
    sprite->SetFPS(fps);
    sprite->animating = fps > 0;
    sprite->looping = looping;
    sprite->SetCurrentFrame(frameIndex);
    sprite->SetPosition(xmlX, sprite->y);
    sprite->SetPosition(sprite->x, xmlY);
    unsigned int width = desc->GetXmlUInt(L"/W", sprite->width);
    sprite->SetSize(width, sprite->height);
    unsigned int height = desc->GetXmlUInt(L"/H", sprite->height);
    sprite->SetSize(sprite->width, height);
    unsigned int scale = desc->GetXmlUInt(L"/Scale", 0x64);
    sprite->SetScale(scale);
    int alpha = desc->GetXmlInt(L"/Alpha", 255);
    sprite->SetAlpha(alpha);
    sprite->SetAnimation(animIndex, true, true);
    sprite->Update(0.0f);
    bool visible = desc->GetXmlBool(L"/Visible", true);
    sprite->SetVisible(visible);
    return sprite;
}
// FUNCTION: PURBLEPLACE 0x01056ed8
NodeButton* __stdcall PurblePlaceUILoader::LoadButton(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadButton() - Couldn't get the button description.");
        return 0;
    }
    wchar_t destination[128];
    if (!desc->GetXmlString(destination, 0x80u, L"/Button"))
    {
        Log(0x10001u, L"PublePlaceUILoader::LoadButton() - Couldn't get the button xml filename.");
        return 0;
    }
    NodeButton* button = static_cast<NodeButton*>(NodeBase::Create(destination, parent));
    if (!button)
    {
        Log(0x10001u, L"PublePlaceUILoader::LoadButton() - Couldn't load the NodeButton.");
        return 0;
    }
    int alpha = desc->GetXmlInt(L"/Alpha", 255);
    (static_cast<NodeSprite*>(button))->SetAlpha(alpha);
    PurblePlaceUILoader::SetNodeMaterial(desc, static_cast<NodeBase*>(button));
    if (!PurblePlaceUILoader::SetNodePos(node, static_cast<NodeBase*>(button)))
    {
        Log(0x10001u, L"PublePlaceUILoader::LoadButton() - Couldn't set the button position.");
        (static_cast<NodeBase*>(button))->DeleteSelf();
        return 0;
    }
    bool visible = desc->GetXmlBool(L"/Visible", true);
    (static_cast<NodeBase*>(button))->SetVisible(visible);
    return button;
}
// FUNCTION: PURBLEPLACE 0x01057104
bool __stdcall PurblePlaceUILoader::LoadWidgets(const XmlNode* node, NodeBase* parent, SortedListW<void*>* widgets,
                                                void*(__stdcall* loader)(const XmlNode*, NodeBase*))
{
    wchar_t nodeName[128];
    memset(nodeName, 0, sizeof(nodeName));
    if (!node)
    {
        Log(0x10001u, L"PurblePlaceUILoader::LoadWidgets() - No xml source given.");
        return false;
    }
    for (unsigned int i = 0; i < node->GetChildCount(); ++i)
    {
        const XmlNode* child = node->GetChild(i);
        child->GetNodeName(nodeName, 0x80u);
        wchar_t* name = child->XPathAttributeSearchSingle(L"/@Name");
        if (!name)
            continue;
        if (widgets->Contains(name) == true)
        {
            Log(0x10001u, L"PurblePlaceUILoader::LoadWidgets() - Duplicate widget name: %s", nodeName);
            return false;
        }
        NodeBase* widget = 0;
        if (loader)
            widget = static_cast<NodeBase*>(loader(child, parent));
        if (!wcsncmp(nodeName, L"NodeButton", 0x0Cu) && !widget)
        {
            widget = PurblePlaceUILoader::LoadButton(child, parent);
            if (!widget)
            {
                Log(0x10001u, L"PurblePlaceUILoader::LoadWidgets() - Failed to load Button named: %s", name);
                return false;
            }
        }
        else if (!wcsncmp(nodeName, L"NodeSprite", 5u) && !widget)
        {
            widget = PurblePlaceUILoader::LoadGraphic(child, parent, 0);
            if (!widget)
            {
                Log(0x10001u, L"PurblePlaceUILoader::LoadWidgets() - Failed to load Image named: %s", name);
                return false;
            }
        }
        else if (!wcsncmp(nodeName, L"NodeLabel", 5u) && !widget)
        {
            widget = PurblePlaceUILoader::LoadLabel(child, parent);
            if (!widget)
            {
                Log(0x10001u, L"PurblePlaceUILoader::LoadWidgets() - Failed to load Label named: %s", name);
                return false;
            }
        }
        if (widget)
        {
            widgets->Add(name, widget);
            PurblePlaceUILoader::LoadWidgets(child, widget, widgets, loader);
        }
        delete[] name;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105735a
NodeButton* __stdcall PurblePlaceUILoader::BindButton(SortedListW<void*>* widgets, const wchar_t* name,
                                                      IEventListener* listener)
{
    void* found = 0;
    if (widgets->TryGet(name, &found))
    {
        NodeBase* button = static_cast<NodeBase*>(found);
        if (button && listener)
            button->AddListener(listener);
        return static_cast<NodeButton*>(button);
    }
    Log(0x10001u, L"PurblePlaceUILoader::Init() - Couldn't find Button named: %s", name);
    return 0;
}
