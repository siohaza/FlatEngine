#include "widgets_internal.h"

// GLOBAL: PURBLEPLACE 0x01021188
static const int g_layerOperations[36] = {6, 1, 1, 1, 5, 1, 2, 6, 0, 0, 0, 0, 0, 2, 4, 3, 5, 3,
                                          0, 1, 1, 3, 5, 3, 0, 1, 4, 3, 5, 3, 0, 1, 1, 3, 5, 3};

// FUNCTION: PURBLEPLACE 0x0105159a FOLDED
void Layer::HandleEvent(Event*) {}

// FUNCTION: PURBLEPLACE 0x0105394d
int __stdcall LayerOperations::GetLayerOperation(unsigned int current, unsigned int added)
{
    Log(0x400000u, L"ComfyCakesGame::GetLayerOperation()::uiCurLayerType == %u", current);
    Log(0x400000u, L"ComfyCakesGame::GetLayerOperation()::uiAddLayerType == %u", added);
    if (current >= 6)
        return 0;
    if (added >= 6)
        return 0;
    return g_layerOperations[6 * current + added];
}
// FUNCTION: PURBLEPLACE 0x0105399b
void Layer::CleanupLayer()
{
    if (node)
    {
        node->DeleteSelf();
        node = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x010539b2
void Layer::StartFadeOutAnimation()
{
    node->SetAnimationTime(fadeAnimation, 0.0f);
    node->ResumeAnimation(fadeAnimation);
}

// FUNCTION: PURBLEPLACE 0x010539d3
void Layer::SetDecorationPosition(unsigned int type, int offsetX, int topOffset, int bottomOffset)
{
    const XmlNode* xml = g_pComfyCakesGame->decorationXml;
    if (!xml)
    {
        Log(0x400001u, L"Layer::SetDecorationPosition() - The coordinate xml was undefined.");
        return;
    }
    int y;
    switch (type)
    {
    case 3:
        node->SetPosition(xml->GetXmlInt(L"/Round/All/UpperLeft/X", -1) - offsetX, node->y);
        y = xml->GetXmlInt(L"/Round/All/UpperLeft/Y", -1);
        break;
    case 4:
        node->SetPosition(xml->GetXmlInt(L"/Rectangle/Wide/UpperLeft/X", -1) - offsetX, node->y);
        y = xml->GetXmlInt(L"/Rectangle/Wide/UpperLeft/Y", -1);
        break;
    case 5:
        node->SetPosition(xml->GetXmlInt(L"/Heart/PointDown/UpperLeft/X", -1) - offsetX, node->y);
        y = xml->GetXmlInt(L"/Heart/PointDown/UpperLeft/Y", -1);
        break;
    default:
        return;
    }
    node->SetPosition(node->x, bottomOffset - topOffset + y);
}

// FUNCTION: PURBLEPLACE 0x01053aa6
bool Layer::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"Layer");
    if (!root)
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Station", station))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the station node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Type", type))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the type node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Flavor", flavor))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the flavor node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, L"Orientation", orientation))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the orientation node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, L"Height", height))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the height node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, L"HeightDelta", heightDelta))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the height delta node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"Shape", shape))
    {
        Log(0x400001u, L"Layer::ToXml() - Failed to append the shape node.");
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01053b9a
bool Layer::FromXml(const XmlNode* xml)
{
    unsigned int stationValue = xml->GetXmlUInt(L"/Station", 0xffffffff);
    unsigned int typeValue = xml->GetXmlUInt(L"/Type", 0xffffffff);
    unsigned int flavorValue = xml->GetXmlUInt(L"/Flavor", 0xffffffff);
    int orientationValue = xml->GetXmlInt(L"/Orientation", -1);
    int heightValue = xml->GetXmlInt(L"/Height", -1);
    int heightDeltaValue = xml->GetXmlInt(L"/HeightDelta", -1);
    unsigned int shapeValue = xml->GetXmlUInt(L"/Shape", 0xffffffff);
    station = stationValue;
    type = typeValue;
    flavor = flavorValue;
    orientation = orientationValue;
    height = heightValue;
    shape = shapeValue;
    heightDelta = heightDeltaValue;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01053cba
bool Layer::InitLayer(const XmlNode* description, NodeBase* parent)
{
    const int missingDelta = -954380;
    wchar_t path[128];
    heightDelta = description->GetXmlInt(L"/Delta", missingDelta);
    if (heightDelta == missingDelta)
    {
        Log(0x400001u, L"Layer::InitLayer() - Failed to get the height delta for a layer.");
    }
    else if (!description->GetXmlString(path, 128, ConUI::pathSprite))
    {
        Log(0x400001u, L"Layer::InitLayer() - Failed to get the sprite name for the layer.");
    }
    else
    {
        node = static_cast<NodeSprite*>(NodeBase::Create(path, parent));
        if (!node)
        {
            Log(0x400001u, L"Layer::InitLayer() - Failed to load the layer sprite.");
        }
        else
        {
            node->SetMaterial(1u);
            node->AddListener(this);
            node->SetClipping(true);
            unsigned int resource = ResourceAnimation::Create(L"UI\\ComfyCakes\\CakeFadeOutAnim.xml", 34);
            fadeAnimation = node->AddAnimation(resource, false);
            if (resource && fadeAnimation)
            {
                node->StopAnimation(fadeAnimation);
                return true;
            }
            Log(0x400001u, L"Layer::InitLayer() - Failed to load the fade out animation.");
        }
    }
    CleanupLayer();
    return false;
}

// FUNCTION: PURBLEPLACE 0x01053dc1
void Layer::SetOrientation(int orientation, unsigned int decorationType, int offsetX, int topOffset, int bottomOffset)
{
    bool wasStation2 = station == 2;
    this->orientation = orientation;
    if (wasStation2)
    {
        SetDecorationPosition(decorationType, offsetX, topOffset, bottomOffset);
        node->SetCurrentFrame(0);
    }
    int currentStation = station;
    int layerKind;
    if (!currentStation || currentStation == 3 || currentStation == 5 || currentStation == 4)
    {
        layerKind = shape;
    }
    else
    {
        if (currentStation != 1)
            return;
        layerKind = type;
    }
    if (layerKind == 4)
        node->SetCurrentFrame(orientation % 2);
    else if (layerKind == 5)
        node->SetCurrentFrame(orientation);
}

// GLOBAL: PURBLEPLACE 0x010b76cc
unsigned int FeatureSet::SHELF_FEATURE_RANGES[3][2] = {{1, 3}, {0, 3}, {0, 4}};

// GLOBAL: PURBLEPLACE 0x010b7668
unsigned int Face::FaceFeatureMultiples[5][5] = {
    {3, 3, 3, 3, 3}, {3, 3, 3, 3, 3}, {3, 3, 3, 3, 3}, {3, 3, 3, 3, 3}, {3, 3, 3, 3, 3},
};

// GLOBAL: PURBLEPLACE 0x010ba198
bool g_bIgnoreAnimComplete = false;

// GLOBAL: PURBLEPLACE 0x010b7028
wchar_t Face::FaceFeatureToName[25][32] = {
    L"RedHair",      L"RedEye",      L"RedNose",      L"RedMouth",    L"RedExtras", L"PurpleHair", L"PurpleEye",
    L"PurpleNose",   L"PurpleMouth", L"PurpleExtras", L"YellowHair",  L"YellowEye", L"YellowNose", L"YellowMouth",
    L"YellowExtras", L"BlueHair",    L"BlueEye",      L"BlueNose",    L"BlueMouth", L"BlueExtras", L"GreenHair",
    L"GreenEye",     L"GreenNose",   L"GreenMouth",   L"GreenExtras",
};

__declspec(noinline) int __stdcall SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Reason reason)
{
    unsigned int textId = reason ? 0x1789u : 0x178au;
    DialogHelper::ShowMessageBox(0x1788u, textId, 1u, MAKEINTRESOURCEW(0xfffe), 0, 0, true);
    ExitProcess(0);
    return 0;
}
