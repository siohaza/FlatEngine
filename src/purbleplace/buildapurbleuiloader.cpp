#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0104028a
FaceFeatureButton* __stdcall BuildAPurbleUILoader::LoadFaceFeatureButton(const XmlNode* node, NodeBase* parent)
{
    FaceFeatureButton* button = new FaceFeatureButton();
    if (!button)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadFaceFeatureButton",
            L"Failed to create an instance of a FaceFeatureButton");
        return 0;
    }
    if (!button->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadFaceFeatureButton(): Failed to init the FaceFeatureButton");
        delete button;
        return 0;
    }
    return button;
}

// FUNCTION: PURBLEPLACE 0x01040315
Face* __stdcall BuildAPurbleUILoader::LoadPurbleFace(const XmlNode* node, NodeBase* parent)
{
    Face* face = new Face();
    if (!face)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadPurbleFace",
            L"Failed to create an instance of a Face");
        return 0;
    }
    if (!face->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadPurbleFace(): Failed to init the Face object");
        delete face;
        return 0;
    }
    return face;
}

// FUNCTION: PURBLEPLACE 0x010403c1
GuessButton* __stdcall BuildAPurbleUILoader::LoadGuessButton(const XmlNode* node, NodeBase* parent)
{
    GuessButton* button = new GuessButton();
    if (!button)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadGuessButton",
            L"Failed to create an instance of a GuessButton");
        return 0;
    }
    if (!button->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadGuessButton(): Failed to init the GuessButton");
        delete button;
        return 0;
    }
    return button;
}

// FUNCTION: PURBLEPLACE 0x0104046d
Curtain* __stdcall BuildAPurbleUILoader::LoadCurtain(const XmlNode* node, NodeBase* parent)
{
    Curtain* curtain = new Curtain();
    if (!curtain)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadCurtain",
            L"Failed to create an instance of the Curtain");
        return 0;
    }
    if (!curtain->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadCurtain(): Failed to init the Curtain");
        delete curtain;
        return 0;
    }
    return curtain;
}

// FUNCTION: PURBLEPLACE 0x010404f8
ColorCountWidget* __stdcall BuildAPurbleUILoader::LoadColorCountWidget(const XmlNode* node, NodeBase* parent)
{
    ColorCountWidget* widget = new ColorCountWidget();
    if (!widget)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadColorCountWidget",
            L"Failed to create an instance of the color count widget");
        return 0;
    }
    if (!widget->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadColorCountWidget() - Failed to init the color count widget");
        delete widget;
        return 0;
    }
    return widget;
}

void ColorCountWidget::OnEvent() {}
// FUNCTION: PURBLEPLACE 0x01040583
Stage* __stdcall BuildAPurbleUILoader::LoadStage(const XmlNode* node, NodeBase* parent)
{
    Stage* stage = new Stage();
    if (!stage)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadStage",
            L"Failed to create an instance of the stage widget");
        return 0;
    }
    if (!stage->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadStage() - Failed to init the stage widget");
        delete stage;
        return 0;
    }
    return stage;
}
// FUNCTION: PURBLEPLACE 0x0104060e
FeatureSet* __stdcall BuildAPurbleUILoader::LoadFeatureSet(const XmlNode* node, NodeBase* parent)
{
    FeatureSet* set = new FeatureSet();
    if (!set)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadFeatureSet",
            L"Failed to create an instance of the feature set");
        return 0;
    }
    if (!set->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadFeatureSet() - Failed to init the feature set");
        delete set;
        return 0;
    }
    return set;
}

// FUNCTION: PURBLEPLACE 0x0104069c
HistoryWindow* __stdcall BuildAPurbleUILoader::LoadHistoryWindow(const XmlNode* node, NodeBase* parent)
{
    HistoryWindow* window = new HistoryWindow();
    if (!window)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadHistoryWindow",
            L"Failed to create an instance of the history window");
        return 0;
    }
    if (!window->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadHistoryWindow() - Failed to init the feature set");
        delete window;
        return 0;
    }
    return window;
}
// FUNCTION: PURBLEPLACE 0x01040727
HistorySlotWidget* __stdcall BuildAPurbleUILoader::LoadHistorySlot(const XmlNode* node, NodeBase* parent)
{
    HistorySlotWidget* slot = new HistorySlotWidget();
    if (!slot)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadHistorySlot",
            L"Failed to create an instance of a HistorySlotWidget");
        return 0;
    }
    if (!slot->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadPurbleFace(): Failed to init the HistorySlotWidget");
        delete slot;
        return 0;
    }
    return slot;
}

// FUNCTION: PURBLEPLACE 0x010407b2
Shelf* __stdcall BuildAPurbleUILoader::LoadShelf(const XmlNode* node, NodeBase* parent)
{
    Shelf* shelf = new Shelf();
    if (!shelf)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleUILoader::LoadShelf",
            L"Failed to create an instance of a Shelf");
        return 0;
    }
    if (!shelf->Init(node, parent))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadShelf(): Failed to init the Shelf");
        delete shelf;
        return 0;
    }
    return shelf;
}

// FUNCTION: PURBLEPLACE 0x0104083d
void* __stdcall BuildAPurbleUILoader::LoadCustomWidget(const XmlNode* node, NodeBase* parent)
{
    wchar_t name[128] = L"";
    if (!node->GetNodeName(name, 0x80u))
    {
        Log(0x40001u, L"BuildAPurbleUILoader::LoadCustomWidget(): Missing node name");
        return 0;
    }
    if (!wcsncmp(name, L"FaceFeatureButton", 0x11u))
        return BuildAPurbleUILoader::LoadFaceFeatureButton(node, parent);
    if (!wcsncmp(name, L"PurbleFace", 0xAu))
        return BuildAPurbleUILoader::LoadPurbleFace(node, parent);
    if (!wcsncmp(name, L"HistorySlot", 0xBu))
        return BuildAPurbleUILoader::LoadHistorySlot(node, parent);
    if (!wcsncmp(name, L"GuessButton", 0xCu))
        return BuildAPurbleUILoader::LoadGuessButton(node, parent);
    if (!wcsncmp(name, L"Shelf", 6u))
        return BuildAPurbleUILoader::LoadShelf(node, parent);
    if (!wcsncmp(name, L"Curtain", 8u))
        return BuildAPurbleUILoader::LoadCurtain(node, parent);
    if (!wcsncmp(name, L"ColorCountWidget", 8u))
        return BuildAPurbleUILoader::LoadColorCountWidget(node, parent);
    if (!wcsncmp(name, L"Stage", 8u))
        return BuildAPurbleUILoader::LoadStage(node, parent);
    if (!wcsncmp(name, L"FeatureSet", 0xAu))
        return BuildAPurbleUILoader::LoadFeatureSet(node, parent);
    if (!wcsncmp(name, L"HistoryWindow", 0xDu))
        return BuildAPurbleUILoader::LoadHistoryWindow(node, parent);
    return 0;
}
