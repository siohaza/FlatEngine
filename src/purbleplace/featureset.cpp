#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01050fa1
void FeatureSet::SetSelectedColor(unsigned int feature, unsigned int color)
{
    Log(0x100000u, L"FeatureSet::SetSelectedColor()::uiFeatureID == %u", feature);
    Log(0x100000u, L"FeatureSet::SetSelectedColor()::uiColorID == %u", color);
    if (feature >= 5)
    {
        Log(0x40001u, L"FeatureSet::SetSelectedColor(): Tried to use a feature ID out of bounds.");
        return;
    }
    if (color >= 5)
    {
        Log(0x40001u, L"FeatureSet:SetSelectedColor(): Tried to use a color ID out of bounds.");
        return;
    }
    FaceFeatureButton*& current = selected[feature];
    if (current && current->feature->color == color)
    {
        current->SetGhost(false, false);
        current = 0;
        return;
    }
    if (current)
        current->SetGhost(false, false);

    FaceFeatureButton* button = buttons[25 * color + 5 * feature + featureVersions[5 * color + feature]];
    current = button;
    button->SetGhost(true, false);
}

void FeatureSet::OnFaceClicked(const wchar_t* name)
{
    (void)name;
}

// FUNCTION: PURBLEPLACE 0x01051052
void FeatureSet::RandomizeFeatureVersions()
{
    for (unsigned int color = 0; color < 5; ++color)
    {
        for (unsigned int feature = 0; feature < 5; ++feature)
            featureVersions[color * 5 + feature] = rand() % Face::FaceFeatureMultiples[color][feature];
    }

    for (unsigned int feature = 0; feature < 5; ++feature)
    {
        int color = debugColor[feature];
        if (color != -1 && debugVersion[feature] != -1)
        {
            featureVersions[5 * color + feature] = debugVersion[feature];
            debugColor[feature] = -1;
            debugVersion[feature] = -1;
            g_pBuildAPurbleGame->face->OverrideRandomFeature(feature, color);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010510d6
void FeatureSet::SetShelfFeatureRange(unsigned int index)
{
    if (index > 2)
        index = 2;
    firstFeature = SHELF_FEATURE_RANGES[index][0];
    lastFeature = SHELF_FEATURE_RANGES[index][1];
}
// FUNCTION: PURBLEPLACE 0x010510ff
bool FeatureSet::Reset(unsigned int features, unsigned int colors, bool randomize)
{
    Log(0x100000u, L"FeatureSet::Reset()::uiNumFeatures == %u", features);
    Log(0x100000u, L"FeatureSet::Reset()::uiNumColors == %u", colors);
    unsigned int range;
    if (features > 3)
        range = (features >= 5) + 1;
    else
        range = 0;
    SetShelfFeatureRange(range);
    returnFocus = 0;
    counts[1] = colors;
    counts[0] = features;
    for (int i = 0; i < 5; ++i)
        selected[i] = 0;
    if (randomize)
        RandomizeFeatureVersions();
    else
        memset(featureVersions, 0, 0x64);
    unsigned int outer = 0;
    unsigned int* multiples = &Face::FaceFeatureMultiples[0][0];
    int* versions = featureVersions;
    FaceFeatureButton** buttonRow = buttons;
    int outerCount = 5;
    do
    {
        unsigned int column = 0;
        int* versionColumn = versions;
        FaceFeatureButton** buttonColumn = buttonRow;
        do
        {
            unsigned int k = 0;
            unsigned int version = static_cast<unsigned int>(*versionColumn);
            if (*multiples)
            {
                FaceFeatureButton** button = buttonColumn;
                do
                {
                    FaceFeatureButton* current = *button;
                    current->ResetAnims();
                    current->SetLocked(true);
                    current->SetGhost(false, true);
                    current->SetCheckBoxState(0);
                    if (outer < colors && column >= firstFeature && column <= lastFeature && k == version && randomize)
                    {
                        current->SetEnabled(true);
                        if (range)
                            current->SetCheckBoxState(1);
                    }
                    else
                    {
                        current->SetEnabled(false);
                    }
                    ++k;
                    ++button;
                } while (k < *multiples);
            }
            ++column;
            versionColumn += 1;
            buttonColumn += 5;
            ++multiples;
        } while (column < 5);
        ++outer;
        --outerCount;
        versions = versionColumn;
        buttonRow = buttonColumn;
    } while (outerCount);
    Shelf** shelf = shelves;
    int row = 3;
    do
    {
        int column = 5;
        do
        {
            if (*shelf)
                (*shelf)->SetVisible(false);
            ++shelf;
            --column;
        } while (column);
        --row;
    } while (row);
    Shelf** activeShelf = &shelves[5 * range];
    int count = 5;
    do
    {
        if (*activeShelf)
        {
            (*activeShelf)->SetVisible(true);
            (*activeShelf)->Arrange();
        }
        ++activeShelf;
        --count;
    } while (count);
    unsigned int index = 0;
    NodeBase** indicator = colorIndicators;
    do
    {
        (*indicator)->SetVisible(index == range);
        ++indicator;
        ++index;
    } while (index < 3);
    return true;
}
// FUNCTION: PURBLEPLACE 0x010512e1
bool FeatureSet::AreAllFeaturesSelected()
{
    Log(0x100000u, L"FeatureSet::AreAllFeaturesSelected()");
    unsigned int first = firstFeature;
    unsigned int last = lastFeature;
    if (first > last)
        return true;
    do
    {
        if (first < 5 && selected[first] == 0)
            return false;
        ++first;
    } while (first <= last);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01051322
bool FeatureSet::AreNoFeaturesSelected()
{
    Log(0x100000u, L"FeatureSet::AreNoFeaturesSelected()");
    unsigned int first = firstFeature;
    unsigned int last = lastFeature;
    if (first > last)
        return true;
    do
    {
        if (first < 5 && selected[first])
            return false;
        ++first;
    } while (first <= last);
    return true;
}
// FUNCTION: PURBLEPLACE 0x01051363
bool FeatureSet::IsFeatureSelected(unsigned int feature)
{
    return selected[feature] != 0;
}

// FUNCTION: PURBLEPLACE 0x0105137b
FaceFeatureButton* FeatureSet::GetFirstMarkedOK(unsigned int feature)
{
    unsigned int counter = 0;
    unsigned int base = 5 * feature;
    int* offsets = &featureVersions[feature];
    FaceFeatureButton* button;
    for (;;)
    {
        button = buttons[base + *offsets];
        if (button->GetEnabled() == true && button->GetCheckBoxState() == 2)
            break;
        ++counter;
        offsets += 5;
        base += 25;
        if (counter >= 5)
            return 0;
    }
    return button;
}

// FUNCTION: PURBLEPLACE 0x010513d7
FaceFeatureButton* FeatureSet::GetFeatureButton(unsigned int feature, unsigned int color)
{
    if (feature >= 5 || color >= 5)
        return 0;
    FaceFeatureButton* button = buttons[25 * color + 5 * feature + featureVersions[5 * color + feature]];
    return button->GetEnabled() ? button : 0;
}

// FUNCTION: PURBLEPLACE 0x01051418
void FeatureSet::Lock(bool locked)
{
    for (unsigned int color = 0; color < 5; ++color)
    {
        for (unsigned int feature = 0; feature < 5; ++feature)
        {
            unsigned int group = 5 * color + feature;
            FaceFeatureButton* button = buttons[5 * group + featureVersions[group]];
            if (button)
                button->SetLocked(locked);
        }
    }
}
// FUNCTION: PURBLEPLACE 0x0105145d
void FeatureSet::MarkFeatureRow(unsigned int feature, unsigned int color)
{
    unsigned int row = 0;
    int base = 5 * feature;
    int* offsets = &featureVersions[feature];
    while (true)
    {
        FaceFeatureButton** slot = &buttons[base + *offsets];
        if ((*slot)->GetEnabled() == true)
        {
            if (row == color)
                (*slot)->SetCheckBoxState(2);
            else
                (*slot)->SetCheckBoxState(3);
        }
        ++row;
        offsets += 5;
        base += 25;
        if (row >= 5)
            break;
    }
}
// FUNCTION: PURBLEPLACE 0x010514c0
void FeatureSet::MarkFeature(unsigned int feature, unsigned int color)
{
    unsigned int version = featureVersions[5 * color + feature];
    unsigned int index = 25 * color + 5 * feature + version;
    FaceFeatureButton** slot = &buttons[index];
    if ((*slot)->GetEnabled() == true)
        (*slot)->SetCheckBoxState(3);
}
// FUNCTION: PURBLEPLACE 0x010514fa
bool FeatureSet::IsFeatureMarked(unsigned int feature, unsigned int color)
{
    if (g_pBuildAPurbleGame->GetGameDifficulty())
        return false;
    unsigned int index = 25 * color + 5 * feature + featureVersions[5 * color + feature];
    FaceFeatureButton** firstSlot = &buttons[index];
    if (!(*firstSlot)->GetEnabled() || (*firstSlot)->GetCheckBoxState() == 3)
        return true;
    unsigned int row = 0;
    int base = 5 * feature;
    int* offsets = &featureVersions[feature];
    for (;;)
    {
        FaceFeatureButton** slot = &buttons[base + *offsets];
        if ((*slot)->GetEnabled() == true && (*slot)->GetCheckBoxState() == 0)
            return false;
        ++row;
        offsets += 5;
        base += 25;
        if (row >= 5)
            return true;
    }
}
// FUNCTION: PURBLEPLACE 0x0105159d
NodeButton* FeatureSet::GetLeftMostButton()
{
    unsigned int outer = 0;
    unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
    int* offsetData = featureVersions;
    while (2)
    {
        unsigned int inner = 0;
        int* offsets = offsetData;
        unsigned int index = outer;
        do
        {
            unsigned int slot = index + *offsets;
            FaceFeatureButton* button = buttons[slot];
            if (button && button->GetEnabled() == true)
            {
                if (difficulty == 0)
                {
                    if (!button->GetIsGhosted() && !button->GetIsLocked())
                        return button->button;
                }
                else
                {
                    if (button->GetIsLocked())
                        continue;
                    if (button->GetIsGhosted() == true)
                        return static_cast<NodeButton*>(button->checkBox->control);
                }
            }
            ++inner;
            index += 5;
            ++offsets;
        } while (inner < 5);
        outer += 25;
        offsetData += 5;
        if (outer < 0x7d)
            continue;
        break;
    }
    return 0;
}
// FUNCTION: PURBLEPLACE 0x0105164c
bool FeatureSet::GetDebugFeature(int feature, int& color, int& version)
{
    if (static_cast<unsigned int>(feature) <= 4)
    {
        color = debugColor[feature];
        version = debugVersion[feature];
        return color != -1 && version != -1;
    }
    return false;
}
// FUNCTION: PURBLEPLACE 0x0105168c
void FeatureSet::SetDebugFeature(int feature, int color, int version)
{
    if (g_bDebugEnabled == true)
    {
        debugColor[feature] = color;
        debugVersion[feature] = version;
    }
}

// FUNCTION: PURBLEPLACE 0x010516b5
bool FeatureSet::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"FeatureSet");
    if (!root)
    {
        Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the root for the feature set xml node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"NumFeatures", counts[0]))
    {
        Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the num features node.");
        return false;
    }
    if (!SerializableData::AppendUInt(root, L"NumColors", counts[1]))
    {
        Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the num colors node.");
        return false;
    }
    XmlNode* selectedNode = SerializableData::AppendEmptyNode(root, L"SelectedButtons");
    if (!selectedNode)
    {
        Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the root for the selected buttons list xml node.");
        return false;
    }
    for (unsigned int i = 0; i < 5; ++i)
    {
        FaceFeatureButton* button = selected[i];
        int value = -1;
        if (button)
            value = button->feature->color;
        if (!SerializableData::AppendInt(selectedNode, tagInt, value))
        {
            Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the selected button array entry.");
            return false;
        }
    }
    XmlNode* featuresNode = SerializableData::AppendEmptyNode(root, L"Features");
    if (!featuresNode)
    {
        Log(0x40001u, L"FeatureSet::ToXml() - Failed to create the root for the <Features> node.");
        return false;
    }
    for (int feature = 0; feature < 5; ++feature)
    {
        for (int color = 0; color < 5; ++color)
        {
            int version = featureVersions[feature * 5 + color];
            FaceFeatureButton* button = buttons[feature * 25 + color * 5 + version];
            if (!button->ToXml(featuresNode))
            {
                Log(0x40001u, L"FeatureSet::ToXml() - Failed to write face feature button(%u, %u, %u) to xml.", feature,
                    color, version);
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01051883
void FeatureSet::Cleanup()
{
    for (int i = 0; i < 5; ++i)
        selected[i] = 0;

    FaceFeatureButton** group = buttons;
    int* selectedVersion = featureVersions;
    for (int color = 0; color < 5; ++color)
    {
        const unsigned int* multiples = Face::FaceFeatureMultiples[color];
        for (int feature = 0; feature < 5; ++feature)
        {
            FaceFeatureButton** button = group;
            for (unsigned int version = 0; version < *multiples; ++version, ++button)
            {
                delete *button;
                *button = 0;
            }
            *selectedVersion++ = 0;
            group += 5;
            ++multiples;
        }
    }

    Shelf** shelf = shelves;
    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 5; ++column, ++shelf)
        {
            if (*shelf)
            {
                delete *shelf;
                *shelf = 0;
            }
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        if (colorIndicators[i])
        {
            colorIndicators[i]->DeleteSelf();
            colorIndicators[i] = 0;
        }
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01051962
unsigned int FeatureSet::GetLeftMostTabIndex()
{
    NodeBase* button = GetLeftMostButton();
    if (button)
        return button->GetTabIndex();
    return static_cast<unsigned int>(-1);
}

// FUNCTION: PURBLEPLACE 0x01051976
bool FeatureSet::FromXml(const XmlNode* node)
{
    if (!node)
    {
        Log(0x100000u, L"FeatureSet::FromXml() - Malformed parent node");
        return false;
    }
    const XmlNode* root = node->XPathElementSearchSingle(L"/FeatureSet");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Unable to find the main feature set node");
        return false;
    }
    unsigned int numFeatures = root->GetXmlUInt(L"/NumFeatures", 0xffffffff);
    if (numFeatures - 3 > 2)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Number of features in grid exceeds limit.");
        return false;
    }
    unsigned int numColors = root->GetXmlUInt(L"/NumColors", 0xffffffff);
    if (numColors - 3 > 2)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Number of colors in grid exceeds limit.");
        return false;
    }
    Reset(numFeatures, numColors, false);
    const XmlNode* featuresNode = root->XPathElementSearchSingle(L"/Features");
    if (!featuresNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Missing features node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** list = featuresNode->XPathElementSearch(L"/Feature", &count);
    if (!list || count != 25)
    {
        Log(0x40001u, L"FeatureSet::FromXml() - Feature list in save game is malformed");
        delete[] list;
        return false;
    }
    unsigned int listIndex = 0;
    for (int feature = 0; feature < 5; ++feature)
    {
        for (int color = 0; color < 5; ++color)
        {
            const XmlNode* child = list[listIndex];
            unsigned int version = child->GetXmlUInt(SettingsXml::versionPath, 0);
            if (version > 2)
            {
                Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Invalid feature version.");
                return false;
            }
            if (child->GetXmlBool(L"/Ghosted", false) == true)
                selected[color] = buttons[feature * 25 + color * 5 + version];
            featureVersions[feature * 5 + color] = static_cast<int>(version);
            FaceFeatureButton* button = buttons[feature * 25 + color * 5 + version];
            if (!button->FromXml(child))
            {
                Log(0x40001u, L"FeatureSet::FromXml() - Failed to write face feature button(%u, %u, %u) to xml.",
                    feature, color, version);
                delete[] list;
                return false;
            }
            ++listIndex;
        }
    }
    delete[] list;
    const XmlNode* selectedNode = root->XPathElementSearchSingle(L"/SelectedButtons");
    if (!selectedNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Failed to find the selected buttons array.");
        return false;
    }
    for (unsigned int color = 0; color < 5; ++color)
    {
        const XmlNode* child = selectedNode->GetChild(color);
        if (!child)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml",
                L"Missing child node in <SelectedButtons> array");
            return false;
        }
        int index = child->GetXmlInt(L"/", -1);
        if (static_cast<unsigned int>(index + 1) > 5)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::FromXml", L"Invalid color index.");
            return false;
        }
        if (index != -1)
        {
            int version = featureVersions[5 * index + static_cast<int>(color)];
            selected[color] = buttons[25 * index + 5 * static_cast<int>(color) + version];
        }
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01051c01
bool FeatureSet::Init(const XmlNode* node, NodeBase* parent)
{
    wchar_t difficultyNames[3][16] = {L"Beginner", L"Intermediate", L"Advanced"};
    wchar_t colorNames[5][16] = {L"Red", L"Purple", L"Yellow", L"Blue", L"Green"};
    wchar_t featureNames[5][16] = {L"Hair", L"Eye", L"Nose", L"Mouth", L"Accessory"};

    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::Init", L"Unable to find the description node");
        Cleanup();
        return false;
    }
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    container->SetPosition(node->GetXmlInt(L"/X", 0), container->y);
    container->SetPosition(container->x, node->GetXmlInt(L"/Y", 0));
    container->SetSize(static_cast<unsigned int>(desc->GetXmlInt(L"/Width", 0)), container->height);
    container->SetSize(container->width, static_cast<unsigned int>(desc->GetXmlInt(L"/Height", 0)));
    container->SetAccessible(true, 0x10u);
    container->SetAccessDescription(L"|63469|Accessibility|Features On The Shelf");
    container->SetAccessName(L"|47133|Accessibility|Shelf");
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::Init", L"Unable to create the parent container");
        Cleanup();
        return false;
    }

    SortedListW<void*> widgets(0x10);
    if (!PurblePlaceUILoader::LoadWidgets(desc, container, &widgets, BuildAPurbleUILoader::LoadCustomWidget))
    {
        Log(0x40001u, L"FeatureSet::Init() - Failed to load widgets from xml");
        Cleanup();
        return false;
    }

    for (unsigned int diff = 0; diff < 3; ++diff)
    {
        NodeBase* indicator = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
        colorIndicators[diff] = indicator;
        indicator->SetSize(0, indicator->height);
        indicator->SetSize(indicator->width, 0);
        indicator->SetVisible(false);
        indicator->MoveToBack();
        for (unsigned int color = 0; color < diff + 3; ++color)
        {
            wchar_t destination[128];
            wcscpy_s(destination, 0x80u, colorNames[color]);
            wcscat_s(destination, 0x80u, L"Stone");
            wcscat_s(destination, 0x80u, difficultyNames[diff]);
            void* widget = 0;
            widgets.TryGet(destination, &widget);
            if (!widget)
            {
                Log(0x40001u, ConUI::loaderErrorFormat, L"FeatureSet::InitFeatureSet()",
                    L"Missing color stone sprite in the cabinate");
                Cleanup();
                return false;
            }
            NodeBase* stone = static_cast<NodeBase*>(widget);
            indicator->ImportNode(stone);
            stone->SetPosition(stone->x - container->x, stone->y);
            stone->SetPosition(stone->x, stone->y - container->y);
        }
    }

    for (unsigned int color = 0; color < 5; ++color)
    {
        for (unsigned int feature = 0; feature < 5; ++feature)
        {
            unsigned int count = Face::FaceFeatureMultiples[color][feature];
            for (unsigned int version = 0; version < count; ++version)
            {
                wchar_t buffer[128];
                wcscpy_s(buffer, 0x80u, colorNames[color]);
                wcscat_s(buffer, 0x80u, featureNames[feature]);
                if (count > 1)
                    swprintf_s(buffer, 0x80u, L"%s%d", buffer, version + 1);
                FaceFeatureButton** slot = &buttons[25 * color + 5 * feature + version];
                void* found = 0;
                widgets.TryGet(buffer, &found);
                *slot = static_cast<FaceFeatureButton*>(found);
                if (!*slot)
                {
                    Log(0x40001u, L"FeatureSet::InitFeatureSet() Missing a FaceFeatureButton named %s", buffer);
                    Cleanup();
                    return false;
                }
                FaceFeature* faceFeature = new FaceFeature(feature, color, version);
                if (!(*slot)->SetFeature(faceFeature))
                {
                    Log(0x40001u, L"FeatureSet::InitFeatureSet(): Unable to assign face feature to button");
                    Cleanup();
                    return false;
                }
            }
        }
    }

    for (unsigned int diff = 0; diff < 3; ++diff)
    {
        for (unsigned int feature = 0; feature < 5; ++feature)
        {
            wchar_t shelfName[128];
            wcscpy_s(shelfName, 0x80u, L"Shelf");
            wcscat_s(shelfName, 0x80u, featureNames[feature]);
            wcscat_s(shelfName, 0x80u, difficultyNames[diff]);
            Shelf** slot = &shelves[diff * 5 + feature];
            void* found = 0;
            widgets.TryGet(shelfName, &found);
            *slot = static_cast<Shelf*>(found);
            if (*slot)
            {
                Log(0x100000u, L"FeatureSet::InitFeatureSet(): Found shelf named %s", shelfName);
                if (!(*slot)->BindFeatures(&widgets))
                {
                    Log(0x40001u, L"FeatureSet::InitFeatureSet(): Unable to bind features for shelf named: %s",
                        shelfName);
                    Cleanup();
                    return false;
                }
                NodeBase* shelfRoot = (*slot)->graphic;
                shelfRoot->SetPosition(shelfRoot->x - container->x, shelfRoot->y);
                shelfRoot->SetPosition(shelfRoot->x, shelfRoot->y - container->y);
                int difficulty = g_pBuildAPurbleGame->GetDifficulty();
                if (static_cast<unsigned int>(difficulty) == diff)
                    (*slot)->SetVisible(true);
                else
                    (*slot)->SetVisible(false);
            }
        }
    }
    return true;
}
