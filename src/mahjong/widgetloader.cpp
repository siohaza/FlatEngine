#include "widgetloader.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/xmlnode.h"
#include "support.h"
#include "../purbleplace/engine.h"
#include "str.h"
#include <string.h>
#include <wchar.h>

// FUNCTION: MAHJONG 0x010230b9
NodeBase* __stdcall WidgetLoader::LoadEmptyNode(const XmlNode* node, NodeBase* parent, IEventListener* listener)
{
    int x = node->GetXmlInt(L"/X", 0);
    int y = node->GetXmlInt(L"/Y", 0);
    unsigned int width = node->GetXmlUInt(L"/W", 0);
    unsigned int height = node->GetXmlUInt(L"/H", 0);
    NodeBase* result = NodeBase::CreateFromType(L"Base", parent, true);
    if (!result)
        return 0;
    result->SetPosition(x, result->y);
    result->SetPosition(result->x, y);
    result->SetSize(width, result->height);
    result->SetSize(result->width, height);
    result->hitTestEnabled = true;
    result->Update(0.0f);
    result->SetVisible(node->GetXmlBool(L"/Visible", true));
    if (listener)
    {
        if (node->XPathElementSearchSingle(L"/Clickable"))
            result->AddListener(listener);
    }
    return result;
}

// FUNCTION: MAHJONG 0x010231a4
NodeSprite* __stdcall WidgetLoader::LoadSprite(const XmlNode* node, NodeBase* parent, IEventListener* listener,
                                               bool forceClickable)
{
    wchar_t spritePath[128] = {0};
    int x = node->GetXmlInt(L"/X", 0);
    int y = node->GetXmlInt(L"/Y", 0);
    int materialClass = 0;
    wchar_t materialName[16] = {0};
    if (node->GetXmlString(materialName, 16, L"/Material") == 1)
    {
        if (!wcsncmp(materialName, L"alpha", 16))
            materialClass = 1;
        else if (!wcsncmp(materialName, L"additive", 16))
            materialClass = 2;
    }
    node->GetXmlString(spritePath, 128, L"/Sprite");
    NodeSprite* sprite = static_cast<NodeSprite*>(NodeBase::Create(spritePath, parent));
    int fps = node->GetXmlInt(L"/FPS", 0);
    bool looping = node->GetXmlBool(L"/Looping", true);
    unsigned int animationIndex = node->GetXmlUInt(L"/AnimIdx", 0);
    unsigned int frameIndex = node->GetXmlUInt(L"/FrameIdx", 0);
    if (!sprite)
        return 0;
    Material* material = g_pRenderManager->GetMaterial(static_cast<MaterialType>(materialClass));
    sprite->SetMaterial(material);
    sprite->SetFPS(fps);
    sprite->animating = fps > 0;
    sprite->looping = looping;
    sprite->SetCurrentFrame(frameIndex);
    sprite->SetPosition(x, sprite->y);
    sprite->SetPosition(sprite->x, y);
    unsigned int width = node->GetXmlUInt(L"/W", sprite->width);
    sprite->SetSize(width, sprite->height);
    unsigned int height = node->GetXmlUInt(L"/H", sprite->height);
    sprite->SetSize(sprite->width, height);
    sprite->SetAnimation(animationIndex, true, true);
    sprite->Update(0.0f);
    sprite->SetVisible(node->GetXmlBool(L"/Visible", true));
    int alpha = node->GetXmlInt(L"/Alpha", 255);
    sprite->SetAlpha(alpha);
    if (listener && (node->XPathElementSearchSingle(L"/Clickable") || forceClickable == true))
    {
        sprite->hitTestEnabled = true;
        sprite->AddListener(listener);
    }
    else
    {
        sprite->hitTestEnabled = false;
    }

    wchar_t* accessName = node->GetXmlStringAlloc(L"/AccessName");
    wchar_t* accessDesc = node->GetXmlStringAlloc(L"/AccessDesc");
    wchar_t* accessValue = node->GetXmlStringAlloc(L"/AccessValue");
    wchar_t* accessAction = node->GetXmlStringAlloc(L"/AccessDefAction");
    wchar_t* accessKey = node->GetXmlStringAlloc(L"/AccessKeyShort");
    if (accessName)
    {
        sprite->SetAccessName(accessName);
        delete[] accessName;
    }
    if (accessDesc)
    {
        sprite->SetAccessDescription(accessDesc);
        delete[] accessDesc;
    }
    if (accessValue)
    {
        sprite->SetAccessValue(accessValue);
        delete[] accessValue;
    }
    if (accessAction)
    {
        sprite->SetAccessDefaultAction(accessAction);
        delete[] accessAction;
    }
    if (accessKey)
    {
        sprite->SetAccessKeyShortcut(accessKey);
        delete[] accessKey;
    }
    return sprite;
}

// FUNCTION: MAHJONG 0x01023509
NodeButton* __stdcall WidgetLoader::LoadButton(const XmlNode* node, NodeBase* parent, IEventListener* listener)
{
    wchar_t spritePath[128] = {0};
    int x = node->GetXmlInt(L"/X", 0);
    int y = node->GetXmlInt(L"/Y", 0);
    int materialClass = 0;
    wchar_t materialName[16] = {0};
    if (node->GetXmlString(materialName, 16, L"/Material") == 1)
    {
        if (!wcsncmp(materialName, L"alpha", 16))
            materialClass = 1;
        else if (!wcsncmp(materialName, L"additive", 16))
            materialClass = 2;
    }
    node->GetXmlString(spritePath, 128, L"/Sprite");
    NodeButton* button = static_cast<NodeButton*>(NodeBase::Create(spritePath, parent));
    if (!button)
        return 0;
    Material* material = g_pRenderManager->GetMaterial(static_cast<MaterialType>(materialClass));
    button->SetMaterial(material);
    button->SetPosition(x, button->y);
    button->SetPosition(button->x, y);
    unsigned int width = node->GetXmlUInt(L"/W", button->width);
    button->SetSize(width, button->height);
    unsigned int height = node->GetXmlUInt(L"/H", button->height);
    button->SetSize(button->width, height);
    button->Update(0.0f);
    button->SetVisible(node->GetXmlBool(L"/Visible", true));
    int alpha = node->GetXmlInt(L"/Alpha", 255);
    button->SetAlpha(alpha);

    wchar_t* accessName = node->GetXmlStringAlloc(L"/AccessName");
    wchar_t* accessDesc = node->GetXmlStringAlloc(L"/AccessDesc");
    wchar_t* accessValue = node->GetXmlStringAlloc(L"/AccessValue");
    wchar_t* accessAction = node->GetXmlStringAlloc(L"/AccessDefAction");
    wchar_t* accessKey = node->GetXmlStringAlloc(L"/AccessKeyShort");
    if (accessName)
    {
        button->SetAccessName(accessName);
        delete[] accessName;
    }
    if (accessDesc)
    {
        button->SetAccessDescription(accessDesc);
        delete[] accessDesc;
    }
    if (accessValue)
    {
        button->SetAccessValue(accessValue);
        delete[] accessValue;
    }
    if (accessAction)
    {
        button->SetAccessDefaultAction(accessAction);
        delete[] accessAction;
    }
    if (accessKey)
    {
        button->SetAccessKeyShortcut(accessKey);
        delete[] accessKey;
    }
    if (listener)
        button->AddListener(listener);
    return button;
}

// FUNCTION: MAHJONG 0x010237c2
NodeLabel* __stdcall WidgetLoader::LoadLabel(const XmlNode* node, NodeBase* parent, IEventListener* listener)
{
    wchar_t fontName[64];
    memcpy(fontName, L"Arial", 12);
    memset(fontName + 6, 0, 0x74);
    int x = node->GetXmlInt(L"/X", 0);
    int y = node->GetXmlInt(L"/Y", 0);
    unsigned int width = node->GetXmlUInt(L"/W", 100);
    unsigned int height = node->GetXmlUInt(L"/H", 100);
    int justify = node->GetXmlInt(L"/Justify", 2);
    unsigned int color = node->GetXmlUInt(L"/Color", 0xFFFFFFFF);
    wchar_t* text = node->GetXmlStringAlloc(L"/Text");
    node->GetXmlString(fontName, 64, L"/FontName");
    int fontSize = node->GetXmlInt(L"/FontSize", 14);
    unsigned int font;
    g_pTextRenderer->CreateDXFont(&font, fontSize, fontName, true, false, false);

    int materialClass = 0;
    wchar_t materialName[16] = {0};
    if (node->GetXmlString(materialName, 16, L"/Material") == 1)
    {
        if (!wcsncmp(materialName, L"alpha", 16))
            materialClass = 1;
        else if (!wcsncmp(materialName, L"additive", 16))
            materialClass = 2;
    }

    NodeLabel* label = static_cast<NodeLabel*>(NodeBase::CreateFromType(L"Label", parent, true));
    if (!label)
        return 0;
    label->SetColor(color);
    label->SetPosition(x, label->y);
    label->SetPosition(label->x, y);
    label->SetSize(width, label->height);
    label->SetSize(label->width, height);
    label->SetFont(font);
    Material* material = g_pRenderManager->GetMaterial(static_cast<MaterialType>(materialClass));
    label->SetMaterial(material);
    label->SetJustify(justify);
    label->Update(0.0f);
    label->SetVisible(node->GetXmlBool(L"/Visible", true));
    int alpha = node->GetXmlInt(L"/Alpha", 255);
    label->SetAlpha(alpha);
    label->interactive = false;
    if (text)
    {
        Str textStr(text);
        label->SetText(textStr.text, textStr.length + 1);
        delete[] text;
    }
    if (listener && node->XPathElementSearchSingle(L"/Clickable"))
        label->AddListener(listener);

    wchar_t* accessName = node->GetXmlStringAlloc(L"/AccessName");
    wchar_t* accessDesc = node->GetXmlStringAlloc(L"/AccessDesc");
    wchar_t* accessValue = node->GetXmlStringAlloc(L"/AccessValue");
    wchar_t* accessAction = node->GetXmlStringAlloc(L"/AccessDefAction");
    wchar_t* accessKey = node->GetXmlStringAlloc(L"/AccessKeyShort");
    if (accessName)
    {
        label->SetAccessName(accessName);
        delete[] accessName;
    }
    if (accessDesc)
    {
        label->SetAccessDescription(accessDesc);
        delete[] accessDesc;
    }
    if (accessValue)
    {
        label->SetAccessValue(accessValue);
        delete[] accessValue;
    }
    if (accessAction)
    {
        label->SetAccessDefaultAction(accessAction);
        delete[] accessAction;
    }
    if (accessKey)
    {
        label->SetAccessKeyShortcut(accessKey);
        delete[] accessKey;
    }
    return label;
}
