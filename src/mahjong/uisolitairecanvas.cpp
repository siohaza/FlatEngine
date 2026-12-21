#include "uisolitairecanvas.h"
#include "../runtime/oberlib/str_ops.h"
#include "gamesolitaire.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/xmlnode.h"
#include "support.h"
#include "../purbleplace/state.h"
#include "tileinfo.h"
#include "tilegrid.h"
#include <windows.h>
#undef PlaySound
#include <string.h>

// GLOBAL: MAHJONG 0x01075bb4

// FUNCTION: MAHJONG 0x01022129
UISolitaireCanvas::~UISolitaireCanvas()
{
    if (m_tipManager)
        delete m_tipManager;
    m_tipManager = 0;
    if (m_tipNode)
    {
        m_tipNode->DeleteSelf();
        m_tipNode = 0;
    }
    if (m_exitButton)
    {
        m_exitButton->DeleteSelf();
        m_exitButton = 0;
    }
    if (m_exitLabel)
    {
        m_exitLabel->DeleteSelf();
        m_exitLabel = 0;
    }
}

// FUNCTION: MAHJONG 0x01022187
void UISolitaireCanvas::ShowTipMessage(wchar_t* message)
{
    if (GameSolitaire::G->m_options.showTips)
    {
        m_tipManager->playAnimations = GameSolitaire::G->m_options.effectiveAnimations;
        m_tipManager->ShowTipIfEnabled(message, false, true);
    }
}

// FUNCTION: MAHJONG 0x010221b6
void UISolitaireCanvas::HideTipMessage()
{
    m_tipManager->HideTip(false);
}

// FUNCTION: MAHJONG 0x010221c1
void UISolitaireCanvas::DestroyLastTip()
{
    m_tipManager->DestroyLastTip();
}
// FUNCTION: MAHJONG 0x010221c9
void UISolitaireCanvas::SetFocusOnLayout(unsigned int index)
{
    if (index < 6)
        g_pUserInterface->SetFocus(m_layoutButtons[index]);
    else
        Log(0x10000u, L"UISolitaireCanvas::UISolitaireCanvas() - Invalid layout, can't set focus");
}

// FUNCTION: MAHJONG 0x010221f6
bool UISolitaireCanvas::Load(const XmlNode* node, NodeBase* parent)
{
    CleanUp();
    if (UICanvas::Load(node, parent))
        return true;
    return false;
}

// FUNCTION: MAHJONG 0x0102221a
void UISolitaireCanvas::SetAccessable(bool accessible)
{
    m_title->SetAccessible(accessible, 0x29u);
    m_titleShadow->SetAccessible(accessible, 0x29u);
    for (int i = 0; i < 6; ++i)
        m_layoutButtons[i]->SetAccessible(accessible, 0x2bu);
}

// FUNCTION: MAHJONG 0x0102225b
void UISolitaireCanvas::Update(float elapsed)
{
    UICanvas::Update(elapsed);
    if (m_pendingLayoutRestart)
    {
        g_pUserInterface->ClearFocusAndLastFocus();
        GameSolitaire::G->RestartGame(true, true, true, false);
        m_pendingLayoutRestart = false;
    }
    if (!GameSolitaire::G->m_state)
    {
        m_chooseLayoutBackground->SetVisible(false);
        for (int i = 0; i < 6; ++i)
            m_layoutButtons[i]->SetVisible(true);
    }
}

// FUNCTION: MAHJONG 0x010222c5
void UISolitaireCanvas::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case 1:
        if (!GameSolitaire::G->m_uiReady)
            return;
        if (event->sender == m_exitButton)
        {
            SendMessageW(g_hWnd, WM_COMMAND, 0x9C42u, 0);
            return;
        }
        for (unsigned int i = 0; i < 6; ++i)
        {
            if (m_layoutButtons[i] == event->sender)
            {
                GameSolitaire::G->PlaySound(static_cast<ESoundId>(5));
                GameSolitaire::G->m_layoutIndex = i;
                m_pendingLayoutRestart = true;
                return;
            }
        }
        return;
    case 21:
    {
        int focusIndex = -1;
        for (unsigned int i = 0; i < 6; ++i)
        {
            if (m_layoutButtons[i] == g_pUserInterface->GetCurrentFocus())
                focusIndex = i;
        }
        if (focusIndex == -1)
            return;
        Event_FocusGetNodeAtDir* focusEvent = static_cast<Event_FocusGetNodeAtDir*>(event);
        int targetIndex;
        switch (focusEvent->direction)
        {
        case 0:
            if (focusIndex < 3)
            {
                targetIndex = focusIndex + 3;
            }
            else
            {
                if (m_exitButton)
                    focusEvent->tabIndex = m_exitButton->GetTabIndex();
                return;
            }
            break;
        case 1:
            if (focusIndex > 2)
            {
                targetIndex = focusIndex - 3;
            }
            else
            {
                if (m_exitButton)
                    focusEvent->tabIndex = m_exitButton->GetTabIndex();
                return;
            }
            break;
        case 2:
            if (focusIndex != 0 && focusIndex != 3)
            {
                targetIndex = focusIndex - 1;
            }
            else
            {
                if (m_exitButton)
                    focusEvent->tabIndex = m_exitButton->GetTabIndex();
                return;
            }
            break;
        case 3:
            if (focusIndex != 2 && focusIndex != 5)
            {
                targetIndex = focusIndex + 1;
            }
            else
            {
                if (m_exitButton)
                    focusEvent->tabIndex = m_exitButton->GetTabIndex();
                return;
            }
            break;
        default:
            return;
        }
        if (static_cast<unsigned int>(targetIndex) > 5)
            return;
        focusEvent->tabIndex = m_layoutButtons[targetIndex]->GetTabIndex();
        break;
    }
    }
}

// FUNCTION: MAHJONG 0x010223da
UISolitaireCanvas::UISolitaireCanvas()
    : m_chooseLayoutBackground(0), m_tipNode(0), m_title(0), m_titleShadow(0), m_exitButton(0), m_exitLabel(0),
      m_tipManager(0), m_pendingLayoutRestart(false)
{
    memset(m_layoutButtons, 0, sizeof(m_layoutButtons));
    memset(m_titleButtons, 0, sizeof(m_titleButtons));
    memset(m_titleShadowButtons, 0, sizeof(m_titleShadowButtons));

    XmlNode* layoutXml = g_pXmlManager->GetXml(L"UI/Board/backgroundLayout.xml");
    if (Load(layoutXml, GameSolitaire::G->m_scene))
    {
        m_chooseLayoutBackground = GetWidget(L"ChooseLayoutBackground");

        for (unsigned int i = 0; i < 6; ++i)
        {
            Str widgetName;
            widgetName.Format(L"Layout%dBtn", i + 1);
            NodeBase* button = GetWidget(widgetName.text);
            m_layoutButtons[i] = button;
            if (!button)
            {
                Log(0x10000u, L"UISolitaireCanvas::UISolitaireCanvas() - Unable to get the layout button nodes");
                return;
            }
            button->handlesDirectionalFocus = true;
            button->AddListener(this);
        }

        m_tipNode = NodeBase::CreateFromType(L"Base", GameSolitaire::G->m_scene, true);
        if (m_tipNode)
        {
            unsigned int width;
            unsigned int height;
            g_pUserInterface->GetLayoutResolution(&width, &height);
            m_tipNode->SetSize(width, m_tipNode->height);
            m_tipNode->SetSize(m_tipNode->width, height);
            m_tipNode->interactive = false;

            XmlNode* tipsXml = g_pXmlManager->GetXml(L"Tips\\Mahjong\\MahjongTips.xml");
            if (tipsXml)
            {
                m_tipManager = new TipManager(tipsXml, m_tipNode, true);
                m_title = GetWidget(L"Title");
                m_titleShadow = GetWidget(L"TitleShadow");
                if (!m_title || !m_titleShadow)
                {
                    Log(0x10000u, L"UISolitaireCanvas::UISolitaireCanvas() - Unable to get the title nodes");
                }
                else
                {
                    for (unsigned int i = 1; i <= 6; ++i)
                    {
                        Str buttonNumber = operator+ <const wchar_t*>(L"Button", ToString(i));
                        Str key = buttonNumber + Str(L"Title");
                        m_titleButtons[i - 1] = GetWidget(key.text);
                        Str keyShadow = buttonNumber + Str(L"TitleShadow");
                        m_titleShadowButtons[i - 1] = GetWidget(keyShadow.text);
                    }

                    if (m_exitLabel)
                    {
                        m_exitLabel->DeleteSelf();
                        m_exitLabel = 0;
                    }
                    if (m_exitButton)
                    {
                        m_exitButton->DeleteSelf();
                        m_exitButton = 0;
                    }

                    if (Engine_IsMediaCenter())
                    {
                        m_exitLabel = NodeBase::Create(L"UI/Board/ExitGameLabel.xml", GameSolitaire::G->m_scene);
                        m_exitLabel->SetPosition(IsRTL() ? 549 : 0, m_exitLabel->y);
                        m_exitLabel->SetPosition(m_exitLabel->x, 10);
                        m_exitLabel->hitTestEnabled = false;
                        m_exitButton = NodeBase::Create(L"UI/Board/ExitGameButton.xml", GameSolitaire::G->m_scene);
                        m_exitButton->SetPosition(IsRTL() ? 549 : 0, m_exitButton->y);
                        m_exitButton->SetPosition(m_exitButton->x, 0);
                        m_exitButton->AddListener(this);
                    }
                }
            }
            else
            {
                Log(0x10000u, L"UISolitaireCanvas::UISolitaireCanvas() - Couldn't open XML");
            }
        }
        else
        {
            Log(0x10000u, L"UISolitaireCanvas::UISolitaireCanvas() - Unable to create the tip node");
        }
    }
}

// FUNCTION: MAHJONG 0x0102276e
void UISolitaireCanvas::SetSolitaireState(ESolitaireState state)
{
    if (state == 0)
    {
        m_tipManager->HideTip(false);
        if (GameSolitaire::G)
        {
            TileGrid* grid = GameSolitaire::G->m_tileGrid;
            if (grid)
                grid->FinishMovementAnimations();
        }
    }
    bool showMenu = state == 0;
    bool showTitle = state == 0;
    m_chooseLayoutBackground->SetVisible(false);
    m_title->SetVisible(showTitle);
    m_titleShadow->SetVisible(showTitle);
    if (m_exitButton)
    {
        m_exitButton->SetVisible(showTitle);
        m_exitLabel->SetVisible(showTitle);
    }
    for (int i = 0; i < 6; ++i)
    {
        m_titleButtons[i]->SetVisible(showTitle);
        m_titleShadowButtons[i]->SetVisible(showTitle);
    }
    for (int i = 0; i < 6; ++i)
    {
        m_layoutButtons[i]->RemoveAllListeners();
        if (state == 0)
            m_layoutButtons[i]->AddListener(this);
        m_layoutButtons[i]->SetVisible(showMenu);
    }
    SetAccessable(showMenu);
}
