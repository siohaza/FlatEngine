#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01041e21
void CakeScreen::Cleanup()
{
    if (background)
    {
        background->DeleteSelf();
        background = 0;
    }
    if (display)
    {
        display->DeleteSelf();
        display = 0;
    }
    if (glass)
    {
        glass->DeleteSelf();
        glass = 0;
    }
    delete cake;
    cake = 0;
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
    if (highlightNode)
    {
        highlightNode->DeleteSelf();
        highlightNode = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01041e88
void CakeScreen::ClearScreen()
{
    delete cake;
    cake = 0;
    if (display)
    {
        display->SetCurrentFrame(0);
        display->StopAnimation(displayAnimation);
    }
}

// FUNCTION: PURBLEPLACE 0x01041eba
void CakeScreen::PlayHighlightAnimation()
{
    highlightNode->ResumeAnimation(highlightAnimation);
}

// FUNCTION: PURBLEPLACE 0x01041ec6
void CakeScreen::SetCake(Cake* newCake, bool animate)
{
    delete cake;
    cake = newCake;
    container->ImportNode(cake->GetContainer());
    int xOffset = 0;
    int yOffset = 0;
    unsigned int count = cake->layerArray.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        Layer* layer = cake->GetLayer(i);
        if (!layer->station)
        {
            if (layer->shape == 5)
            {
                int orientation = layer->orientation;
                --yOffset;
                if (orientation == 1)
                    xOffset = -5;
                if (orientation == 2)
                    xOffset = -7;
                if (orientation == 3)
                    xOffset = -5;
            }
            else
            {
                yOffset += 3;
            }
        }
        NodeBase* node = layer->node;
        node->SetPosition(static_cast<int>(static_cast<double>(0.8f) * static_cast<double>(node->x)),
                          static_cast<int>(static_cast<double>(node->y) * static_cast<double>(0.8f)));
        node->SetScale(80);
    }
    cake->SetXPos(xOffset + cakeX);
    cake->SetYPos(yOffset + cakeY);
    cake->SetWaxPaperVisibility(false);
    cake->SetVisible(false);
    g_pRenderManager->Render(true);
    GameAudio::PlaySoundProto(0x18, false, 0);
    display->ResumeAnimation(displayAnimation);
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations() || !animate)
        display->CompleteAnimation(displayAnimation, false);
    if (glass)
        glass->MoveToFront();
}

// FUNCTION: PURBLEPLACE 0x01042026
bool CakeScreen::SetCakeFromXml(const XmlNode* node)
{
    Cake* newCake = new Cake();
    if (!newCake)
        return false;
    if (!newCake->Init(0))
    {
        Log(0x400001u, L"CakeScreen::SetCakeFromBuffer() - Couldn't init the cake.");
        delete newCake;
        return false;
    }
    if (!static_cast<SerializableData*>(newCake)->FromXml(node))
    {
        Log(0x400001u, L"CakeScreen::SetCakeFromBuffer() - Couldn't rebuild the cake from the string.");
        delete newCake;
        return false;
    }
    SetCake(newCake, false);
    return true;
}
// FUNCTION: PURBLEPLACE 0x010420bc
Cake* CakeScreen::GetCake()
{
    return cake;
}
// FUNCTION: PURBLEPLACE 0x010420c0
bool CakeScreen::GetCakeToXml(XmlNode* node)
{
    return cake->ToXml(node);
}

// FUNCTION: PURBLEPLACE 0x01042123
bool CakeScreen::Init(const XmlNode* node, NodeBase* parent)
{
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to create the container for the screen.");
        Cleanup();
        return false;
    }
    cakeX = node->GetXmlInt(L"/CakeX", -954380);
    if (cakeX == -954380)
    {
        Log(0x400001u, L"CakeScreen::Init() - Failed to get the cake x position.");
        Cleanup();
        return false;
    }
    cakeY = node->GetXmlInt(L"/CakeY", -954380);
    if (cakeY == -954380)
    {
        Log(0x400001u, L"CakeScreen::Init() - Failed to get the cake y position.");
        Cleanup();
        return false;
    }
    wchar_t destination[128];
    if (!node->GetXmlString(destination, 0x80u, L"/BackgroundSprite"))
    {
        Log(0x400001u, L"CakeScreen::Init() - Failed to get the background sprite string.");
        Cleanup();
        return false;
    }
    background = static_cast<NodeSprite*>(NodeBase::Create(destination, container));
    if (!background)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to load up the background sprite.");
        Cleanup();
        return false;
    }
    const XmlNode* screenNode = node->XPathElementSearchSingle(L"/ScreenSprite");
    if (!screenNode)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to get the screen sprite node.");
        Cleanup();
        return false;
    }
    display = PurblePlaceUILoader::LoadGraphic(screenNode, container, 0);
    if (!display)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to load up the screen sprite.");
        Cleanup();
        return false;
    }
    if (!node->GetXmlString(destination, 0x80u, L"/ScreenAnim"))
    {
        Log(0x400001u, L"CakeScreen::Init() - Failed to get the screen animation name.");
        Cleanup();
        return false;
    }
    unsigned int screenAnim = ResourceAnimation::Create(destination, 0x80u);
    if (!screenAnim)
    {
        Log(0x400001u, L"CakeScreen::Init() - Failed to create the screen animation.");
        Cleanup();
        return false;
    }
    displayAnimation = display->AddAnimation(screenAnim, false);
    display->StopAnimation(displayAnimation);
    display->AddListener(this);
    const XmlNode* glassNode = node->XPathElementSearchSingle(L"/GlassSprite");
    if (!glassNode)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to get the glass sprite node.");
        Cleanup();
        return false;
    }
    glass = PurblePlaceUILoader::LoadGraphic(glassNode, container, 0);
    if (!glass)
    {
        Log(0x400001u, L"%s - %s", L"CakeScreen::Init()", L"Failed to load up the glass sprite.");
        Cleanup();
        return false;
    }
    const XmlNode* highlightXml = node->XPathElementSearchSingle(L"/HighlightSprite");
    if (!highlightXml)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight sprite xml.");
        Cleanup();
        return false;
    }
    highlightNode = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(highlightXml, container, 0));
    if (!highlightNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight sprite graphic.");
        Cleanup();
        return false;
    }
    highlightNode->AddListener(this);
    static_cast<NodeSprite*>(highlightNode)->SetAlpha(0);
    static_cast<NodeBase*>(highlightNode)->hitTestEnabled = false;
    highlightNode->SetAccessible(false, 0x28u);
    const XmlNode* highlightAnim = node->XPathElementSearchSingle(L"/HighlightAnim");
    if (!highlightAnim)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight animaton xml.");
        Cleanup();
        return false;
    }
    if (!highlightAnim->GetNodeValue(destination, 0x80u))
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to get the highlight animation node value.");
        Cleanup();
        return false;
    }
    unsigned int highlightState = ResourceAnimation::Create(destination, 0x80u);
    if (!highlightState)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to create the animation.");
        Cleanup();
        return false;
    }
    highlightAnimation = highlightNode->AddAnimation(highlightState, false);
    highlightNode->StopAnimation(highlightAnimation);
    return true;
}

// FUNCTION: PURBLEPLACE 0x010423d0
void CakeScreen::HandleEvent(Event* event)
{
    if (cake && event && event->type == Event::AnimationComplete && event->sender == display)
        cake->SetVisible(true);
}
