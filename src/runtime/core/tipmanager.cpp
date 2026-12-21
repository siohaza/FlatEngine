#include "tips.h"
#include "nodebase.h"
#include "state.h"
#include "widgets.h"
#include "engine.h"
#include "timer.h"
#include "xmlnode.h"
#include "../oberlib/dialog.h"
#include "../oberlib/logging.h"
#include <windows.h>
#include <string.h>
#include <wchar.h>

TipManager::TipInfo::TipInfo()
    : enabled(false), duration(0.0f), captureGlobalClick(true), noTimeout(false), maxHeight(0), maxWidth(0),
      minHeight(0), minWidth(0), imageWidth(0), imageHeight(0), type(1)
{
}

TipManager::TipInfo::~TipInfo() {}

static void ReadTipText(const XmlNode* node, const wchar_t* path, Str& result)
{
    wchar_t* text = node->GetXmlStringAlloc(path);
    if (text)
    {
        result = text;
        delete[] text;
    }
}

static bool TipTextEquals(const XmlNode* node, const wchar_t* path, const wchar_t* expected)
{
    wchar_t* text = node->GetXmlStringAlloc(path);
    if (!text)
        return false;
    bool equal = wcscmp(text, expected) == 0;
    delete[] text;
    return equal;
}

void TipManager::RestoreNewTipDefaults()
{
    defaultIntroStyle = L"Tips\\Styles\\White\\TipStyle.xml";
    defaultHelpStyle = L"Tips\\Styles\\Green\\TipStyle.xml";
    defaultErrorStyle = L"Tips\\Styles\\Red\\TipStyle.xml";
}

void TipManager::parseXml(const XmlNode* xml)
{
    if (!xml)
        return;
    unsigned int count = 0;
    const XmlNode** list = xml->XPathElementSearch(L"/Tip", &count);
    if (!list)
        return;
    for (unsigned int i = 0; i < count; ++i)
    {
        const XmlNode* node = list[i];
        TipInfo* info = new TipInfo;
        if (!info)
            break;
        ReadTipText(node, L"/Id", info->id);
        ReadTipText(node, L"/Title", info->title);
        ReadTipText(node, L"/Message", info->message);
        info->enabled = true;
        info->duration = node->GetXmlFloat(L"/Duration", 0.0f);
        if (info->duration == 0.0f)
            info->duration = 30.0f;
        info->maxHeight = node->GetXmlInt(L"/MaxHeight", -1);
        info->maxWidth = node->GetXmlInt(L"/MaxWidth", -1);
        info->minHeight = node->GetXmlInt(L"/MinHeight", -1);
        info->minWidth = node->GetXmlInt(L"/MinWidth", -1);
        info->imageWidth = node->GetXmlInt(L"/ImageWidth", 0);
        info->imageHeight = node->GetXmlInt(L"/ImageHeight", 0);
        info->captureGlobalClick = true;
        if (TipTextEquals(node, L"/CaptureGlobalClick", L"false"))
            info->captureGlobalClick = false;
        info->noTimeout = false;
        if (TipTextEquals(node, L"/NoTimeout", L"true"))
            info->noTimeout = true;
        info->type = 1;
        if (TipTextEquals(node, L"/Type", L"Intro"))
            info->type = 0;
        else if (TipTextEquals(node, L"/Type", L"Error"))
            info->type = 2;
        if (!info->id.text || !info->id.text[0])
        {
            Log(0x2000u, L"parseXml() : Tips must have an id (%i)", i);
            delete info;
            continue;
        }
        tips.Add(info->id.text, info);
    }
    delete[] list;
}

TipManager::TipManager(const XmlNode* xml, NodeBase* parent, bool attachListeners)
    : tipActive(0), lastTip(0), timerEvent(0), parent(parent), lastParent(0), listenersAttached(false),
      playAnimations(true)
{
    RestoreNewTipDefaults();
    if (attachListeners)
        AttachGlobalListeners();
    parseXml(xml);
    if (tips.Contains(L"PinIntro"))
    {
        ShowTipIfEnabledAtLoc(L"PinIntro", false, 0, 0, 0, true);
        HideTip(true);
    }
    if (tips.Contains(L"PinHelp"))
    {
        ShowTipIfEnabledAtLoc(L"PinHelp", false, 0, 0, 0, true);
        HideTip(true);
    }
    if (tips.Contains(L"PinError"))
    {
        ShowTipIfEnabledAtLoc(L"PinError", false, 0, 0, 0, true);
        HideTip(true);
    }
}

void TipManager::HandleEvent(Event* event)
{
    if (!event)
        return;
    if (event->type == Event::MouseDown)
    {
        if (tipActive && tipActive->captureGlobalClick)
        {
            bool handled = false;
            if (g_pRenderManager)
            {
                int x = g_pUserInterface ? g_pUserInterface->mouseX : 0;
                int y = g_pUserInterface ? g_pUserInterface->mouseY : 0;
                for (unsigned int i = g_pRenderManager->topLevelNodes.count; i-- > 0;)
                {
                    NodeBase* node = g_pRenderManager->topLevelNodes.data[i];
                    if (node && node->HitTest(x, y, true))
                    {
                        handled = true;
                        break;
                    }
                }
            }
            if (handled && event->type == Event::MouseDown)
                static_cast<Event_Mouse*>(event)->handled = true;
        }
        HideTip(false);
    }
    else if (event->type == Event::Timer)
    {
        HideTip(false);
    }
    else if (event->type == Event::KeyDown)
    {
        unsigned short key = static_cast<Event_Key*>(event)->key;
        if (key == VK_ESCAPE || key == VK_LEFT || key == VK_UP || key == VK_RIGHT || key == VK_DOWN ||
            key == VK_SPACE || key == VK_RETURN || key == VK_TAB)
            HideTip(false);
    }
}

TipManager::~TipManager()
{
    RemoveGlobalListeners();
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (parent)
        parent->DestroyTip();
    for (unsigned int i = 0; i < tips.count; ++i)
        delete tips.values[i];
    tips.RemoveAll(true);
    tipActive = 0;
    lastTip = 0;
    lastParent = 0;
}

void TipManager::GetDisabledTips(Array<Str*>& tipsList)
{
    for (unsigned int i = 0; i < tips.count; ++i)
    {
        TipInfo* info = tips.values[i];
        if (info && !info->enabled)
            tipsList.Add(new Str(tips.keys[i]));
    }
}

bool TipManager::IsTipEnabled(const wchar_t* name)
{
    TipInfo* info = 0;
    if (name && tips.TryGet(name, &info) && info)
        return info->enabled;
    return false;
}

void TipManager::AttachGlobalListeners()
{
    if (listenersAttached)
        return;
    listenersAttached = true;
    if (g_pUserInterface)
    {
        g_pUserInterface->AddGlobalMouseHandler(this);
        g_pUserInterface->AddGlobalKeyHandler(this);
    }
}

void TipManager::RemoveGlobalListeners()
{
    if (!listenersAttached)
        return;
    listenersAttached = false;
    if (g_pUserInterface)
    {
        g_pUserInterface->RemoveGlobalMouseHandler(this);
        g_pUserInterface->RemoveGlobalKeyHandler(this);
    }
}

void TipManager::ToggleTipEnabled(const wchar_t* name, bool enabled)
{
    TipInfo* info = 0;
    if (name && tips.TryGet(name, &info))
    {
        info->enabled = enabled;
        Log(0x2000u, L"Tip enabled (id %s) state set to %d", name, enabled ? 1 : 0);
    }
    else
    {
        Log(0x2000u, L"ToggleTipEnabled() : Couldn't find tip : %s", name ? name : L"");
    }
}

void TipManager::DestroyTip()
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (parent)
        parent->DestroyTip();
    lastParent = parent;
    lastTip = tipActive;
    tipActive = 0;
}

void TipManager::HideTip(bool immediate)
{
    if (timerEvent)
    {
        if (g_pTimer)
            g_pTimer->DeleteEvent(timerEvent);
        timerEvent = 0;
    }
    if (tipActive)
    {
        Log(0x2000u, L"Hide tip");
        bool animate = !immediate && playAnimations;
        if (parent)
            parent->HideTip(animate);
        lastParent = parent;
        lastTip = tipActive;
        tipActive = 0;
    }
}

void TipManager::DestroyLastTip()
{
    if (lastParent)
        lastParent->DestroyTip();
}

void TipManager::ClearTipQueue() {}

bool TipManager::ShowTipIfEnabledAtLoc(const wchar_t* name, bool disableAfterShow, int x, int y, NodeSprite* sprite,
                                       bool pinResources, ...)
{
    if (!Engine_IsForegroundWindow())
        return false;
    TipInfo* info = 0;
    if (!name || !tips.TryGet(name, &info) || !info)
    {
        Log(0x2000u, L"ShowTipIfEnabled() : Couldn't find tip : %s", name ? name : L"");
        return false;
    }
    if (!info->enabled)
        return false;
    DestroyTip();
    if (disableAfterShow)
        info->enabled = false;
    tipActive = info;
    const wchar_t* stylePath = defaultIntroStyle.text;
    if (info->type == 1)
        stylePath = defaultHelpStyle.text;
    else if (info->type == 2)
        stylePath = defaultErrorStyle.text;
    if (!stylePath)
        stylePath = defaultHelpStyle.text;

    wchar_t* title = LocalizeMessage(info->title.text ? info->title.text : L"");
    wchar_t* message = LocalizeMessage(info->message.text ? info->message.text : L"");
    Tip::TipSource source;
    memset(&source, 0, sizeof(source));
    source.parent = parent;
    source.stylePath = stylePath;
    source.title = title;
    source.message = message;
    source.minWidth = info->minWidth > 0 ? info->minWidth : 220;
    source.minHeight = info->minHeight > 0 ? info->minHeight : 100;
    source.maxWidth = info->maxWidth > 0 ? info->maxWidth : 800;
    source.maxHeight = info->maxHeight > 0 ? info->maxHeight : 350;
    source.imageWidth = info->imageWidth;
    source.imageHeight = info->imageHeight;
    source.sprite = sprite;
    bool result = false;
    if (parent)
    {
        result = parent->ShowTip(&source, pinResources != 0);
        if (result)
            parent->SetPosition(x, y);
    }
    if (title)
        LocalFree(title);
    if (message)
        LocalFree(message);
    if (result)
    {
        timerEvent = 0;
        if (!info->noTimeout && g_pTimer)
            timerEvent = g_pTimer->CreateTimerEvent(this, info->duration, 0);
    }
    else
    {
        tipActive = 0;
    }
    return result;
}

bool TipManager::ShowTipIfEnabled(const wchar_t* name, bool disableAfterShow, bool disableRollover, ...)
{
    bool result = ShowTipIfEnabledAtLoc(name, disableAfterShow, 0, 0, 0, false);
    if (result && parent && parent->tip)
    {
        unsigned int tipHeight = parent->tip->GetHeight();
        unsigned int availableHeight = parent->height;
        if (!availableHeight && g_pUserInterface)
            availableHeight = g_pUserInterface->layoutHeight;
        int y = static_cast<int>(availableHeight) - static_cast<int>(tipHeight);
        if (y < 0)
            y = 0;
        parent->SetPosition(0, y);
    }
    if (result && disableRollover)
        SetRolloverDisabled();
    return result;
}

void TipManager::SetRolloverDisabled()
{
    if (parent)
        parent->SetTipRolloverDisabled();
}

Str TipManager::GetActiveTipName()
{
    if (tipActive && tipActive->id.text)
        return Str(tipActive->id.text);
    return Str();
}
