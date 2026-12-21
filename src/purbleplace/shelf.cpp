#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010573ae
void Shelf::SetVisible(bool visible)
{
    Log(0x100000u, L"Shelf::SetVisible()::bFlag == %d", visible);
    graphic->SetVisible(visible);
    unsigned int role = graphic->GetAccessRole();
    graphic->SetAccessible(false, role);
}

// FUNCTION: PURBLEPLACE 0x01057414
void Shelf::Arrange()
{
    Log(0x100000u, L"Shelf::Arrange()::m_aButtons.GetSize() == %u", first.count);
    if (first.count != second.count)
    {
        Log(0x40001u, L"Shelf::Arrange() - Unequal number of buttons and positions");
        return;
    }
    for (unsigned int i = 0; i < first.count; ++i)
    {
        NodeBase* node = first.data[i]->node;
        node->SetPosition(graphic->x + second.data[i], node->y);
        node->SetPosition(node->x, itemsY + graphic->y);
    }
}

// FUNCTION: PURBLEPLACE 0x0105748d
void Shelf::Cleanup()
{
    if (graphic)
    {
        graphic->DeleteSelf();
        graphic = 0;
    }
    first.RemoveAll();
    first.FreeExtra();
    second.RemoveAll();
    second.FreeExtra();
    itemList = 0;
}

// FUNCTION: PURBLEPLACE 0x010574bc
bool Shelf::BindFeatures(SortedListW<void*>* widgets)
{
    if (!widgets)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Shelf::BindFeatures", L"Missing the widget list.");
        Cleanup();
        return false;
    }
    if (!itemList)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Shelf::BindFeatures", L"Missing the Shelf description.");
        Cleanup();
        return false;
    }
    first.count = 0;
    for (unsigned int i = 0; i < itemList->GetChildCount(); ++i)
    {
        const XmlNode* child = itemList->GetChild(i);
        wchar_t name[128];
        name[0] = 0;
        child->GetNodeName(name, 0x80u);
        void* widget = 0;
        widgets->TryGet(name, &widget);
        if (!widget)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"Shelf::BindFeatures", L"Couldn't find FaceFeatureButton");
            Cleanup();
            return false;
        }
        first.Add(static_cast<FaceFeatureButton*>(widget));
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010575f1
bool Shelf::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    graphic = PurblePlaceUILoader::LoadGraphic(node, parent, 0);
    if (!graphic)
    {
        Log(0x40001u, L"Shelf::Init(): Failed to load the shelf sprite");
        return false;
    }
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Shelf::Init", L"Couldn't get the Shelf description.");
        Cleanup();
        return false;
    }
    itemList = desc->XPathElementSearchSingle(L"/ItemList");
    if (!itemList)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Shelf::Init", L"Couldn't get the ItemList.");
        Cleanup();
        return false;
    }
    itemsY = desc->GetXmlInt(L"/ItemsY", 0);
    for (unsigned int i = 0; i < itemList->GetChildCount(); ++i)
    {
        const XmlNode* child = itemList->GetChild(i);
        wchar_t string[32];
        child->GetNodeValue(string, 0x20u);
        string[31] = 0;
        int value = static_cast<int>(wcstol(string, 0, 10));
        second.Add(value);
    }
    return true;
}
