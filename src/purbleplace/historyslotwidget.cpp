#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010528a7
void HistorySlotWidget::SetContentsVisible(bool visible)
{
    first->SetVisible(visible);
    second->SetVisible(visible);
    face->GetContainer()->SetVisible(visible);
}

// FUNCTION: PURBLEPLACE 0x010528dc
__declspec(noinline) bool HistorySlotWidget::SetFaceTemplate(const XmlNode* node)
{
    if (face)
        return face->SetTemplate(node);
    Log(0x200000u, L"HistorySlotWidget::SetFaceTemplate() - NULL purble face");
    return false;
}

// FUNCTION: PURBLEPLACE 0x01052905
void HistorySlotWidget::Cleanup()
{
    if (node04)
    {
        node04->DeleteSelf();
        node04 = 0;
    }
    if (first)
    {
        first->DeleteSelf();
        first = 0;
    }
    if (second)
    {
        second->DeleteSelf();
        second = 0;
    }
    delete face;
    NodeBase* node = node00;
    bool empty = node00 == 0;
    face = 0;
    if (!empty)
    {
        node->DeleteSelf();
        node00 = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x0105295b
__declspec(noinline) HistorySlotWidget::~HistorySlotWidget()
{
    Cleanup();
}
// FUNCTION: PURBLEPLACE 0x0105295d
bool HistorySlotWidget::Init(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init",
            L"Couldn't get the HistorySlot description.");
        Cleanup();
        return false;
    }
    const XmlNode* guessTemp = desc->XPathElementSearchSingle(L"/GuessTemp");
    if (!guessTemp)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init",
            L"Missing the Guess temp sprite XML for History slot");
        Cleanup();
        return false;
    }
    const XmlNode* rcrf = desc->XPathElementSearchSingle(L"/RCRFLabel");
    if (!rcrf)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Missing RCRFLabel XML for History slot");
        Cleanup();
        return false;
    }
    const XmlNode* rcwf = desc->XPathElementSearchSingle(L"/RCWFLabel");
    if (!rcwf)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Missing RCWFLabel XML for History slot");
        Cleanup();
        return false;
    }
    const XmlNode* faceXml = desc->XPathElementSearchSingle(L"/PurbleFace");
    if (!faceXml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init",
            L"Missing Purble Face XML for History slot");
        Cleanup();
        return false;
    }
    node00 = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!node00)
    {
        Log(0x40001u, L"HistorySlotWidget::Init(): Failed to create the container.");
        return false;
    }
    int x = node->GetXmlInt(L"/X", 0);
    node00->SetPosition(x, node00->y);
    int y = node->GetXmlInt(L"/Y", 0);
    node00->SetPosition(node00->x, y);
    unsigned int width = desc->GetXmlInt(L"/W", 100);
    node00->SetSize(width, node00->height);
    unsigned int height = desc->GetXmlInt(L"/H", 100);
    node00->SetSize(node00->width, height);
    NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(guessTemp, node00, 0);
    node04 = static_cast<NodeBase*>(graphic);
    if (!graphic)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Failed to load the guess temp sprite");
        Cleanup();
        return false;
    }
    graphic->interactive = false;
    Face* custom = static_cast<Face*>(BuildAPurbleUILoader::LoadCustomWidget(faceXml, node00));
    face = custom;
    if (!custom)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Failed to load the Purble face");
        Cleanup();
        return false;
    }
    custom->GetContainer()->interactive = false;
    NodeSprite* rcrfSprite = PurblePlaceUILoader::LoadGraphic(rcrf, node00, 0);
    first = static_cast<NodeBase*>(rcrfSprite);
    if (!rcrfSprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Failed to load the RCRF number sprite");
        Cleanup();
        return false;
    }
    rcrfSprite->interactive = false;
    NodeSprite* rcwfSprite = PurblePlaceUILoader::LoadGraphic(rcwf, node00, 0);
    second = static_cast<NodeBase*>(rcwfSprite);
    if (!rcwfSprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistorySlotWidget::Init", L"Failed to load the RCWF number sprite");
        Cleanup();
        return false;
    }
    rcwfSprite->interactive = false;
    SetContentsVisible(false);
    return true;
}
