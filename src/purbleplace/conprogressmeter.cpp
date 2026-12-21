#include "widgets_internal.h"

static inline NodeSprite* IndicatorAt(const Array<XmlNode*>& buttons, unsigned int index)
{
    return reinterpret_cast<NodeSprite*>(buttons.data[index]);
}

// FUNCTION: PURBLEPLACE 0x01062fc1
void ProgressMeter::Init()
{
    round = g_pConcentrationGame->round;
}
// FUNCTION: PURBLEPLACE 0x01062ff4
void ProgressMeter::Update()
{
    Board* board = g_pConcentrationGame->board;
    if (!board || board->introDone != 1 || showingFinal || !board->layout)
        return;
    for (unsigned int i = 0; i < buttons.count && i < board->layout->numLevels; ++i)
    {
        NodeSprite* indicator = IndicatorAt(buttons, i);
        unsigned int frame = i < round->GetLevel() ? 1 : 0;
        if (indicator->currentFrame != frame)
            indicator->SetCurrentFrame(frame);
    }
}

// FUNCTION: PURBLEPLACE 0x0106306c
void ProgressMeter::CleanUpGame()
{
    showingFinal = false;
    for (unsigned int i = 0; i < buttons.count; ++i)
    {
        IndicatorAt(buttons, i)->SetCurrentFrame(0);
        IndicatorAt(buttons, i)->SetVisible(false);
    }
}
// FUNCTION: PURBLEPLACE 0x010630a0
void ProgressMeter::DisplayFinal()
{
    int count = g_pConcentrationGame->board->layout->numLevels;
    if (count <= 0 || count > buttons.count)
        return;
    showingFinal = true;
    IndicatorAt(buttons, count - 1)->SetCurrentFrame(1);
    g_pRenderManager->Render(true);
}
// FUNCTION: PURBLEPLACE 0x010630ce
bool ProgressMeter::InitUI(NodeBase* parent)
{
    showingFinal = false;
    if (!g_pConcentrationGame->uiInitialized)
    {
        container = g_pConcentrationGame->uiLoader->LoadProgressContainer(parent);
        if (!container)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, ConUI::labelLoadProgressContainer, L"Progress Container Failed");
            return false;
        }
        buttons.RemoveAll();
        for (unsigned int i = 0; i < 4; ++i)
        {
            CardBacks** back = &g_pConcentrationGame->board->backs.data[i];
            NodeSprite* indicator = static_cast<NodeSprite*>(NodeBase::Create((*back)->progPath, container));
            indicator->SetVisible(false);
            unsigned int spacing = g_pConcentrationGame->uiLoader->GetProgressIndicatorYOffSet();
            indicator->SetPosition(indicator->x, i * spacing);
            indicator->animating = false;
            buttons.Add(reinterpret_cast<XmlNode*>(indicator));
        }
    }
    for (unsigned int i = 0; i < buttons.count && i < g_pConcentrationGame->board->layout->numLevels; ++i)
    {
        if (i < round->GetLevel())
            IndicatorAt(buttons, i)->SetCurrentFrame(1);
        else
            IndicatorAt(buttons, i)->SetCurrentFrame(0);
        IndicatorAt(buttons, i)->animating = false;
        IndicatorAt(buttons, i)->SetVisible(true);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010631e1
void ProgressMeter::FreeUI()
{
    for (unsigned int i = 0; i < buttons.count; ++i)
    {
        XmlNode** slot = &buttons.data[i];
        if (*slot)
        {
            IndicatorAt(buttons, i)->DeleteSelf();
            buttons.data[i] = 0;
        }
    }
    buttons.RemoveAll();
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}
