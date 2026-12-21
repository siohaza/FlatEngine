#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0104e0a3
void __stdcall SetDebugFeature(unsigned int feature, unsigned int menuBaseId, UINT uIDCheckItem)
{
    if (!g_pPurblePlaceManager || g_pPurblePlaceManager->state == 1)
    {
        int color = -1;
        int version = -1;
        if (g_pBuildAPurbleGame->featureSet->GetDebugFeature(feature, color, version) == true)
        {
            UINT id = menuBaseId + version + 3 * color;
            HMENU menu = GetMenu(g_hWnd);
            CheckMenuItem(menu, id, 0);
        }
        color = static_cast<int>((uIDCheckItem - menuBaseId) / 3);
        version = static_cast<int>((uIDCheckItem - menuBaseId) % 3);
        g_pBuildAPurbleGame->face->OverrideRandomFeature(static_cast<int>(feature), color);
        g_pBuildAPurbleGame->featureSet->SetDebugFeature(static_cast<int>(feature), color, version);
        HMENU menu = GetMenu(g_hWnd);
        CheckMenuItem(menu, uIDCheckItem, 8u);
    }
}
// FUNCTION: PURBLEPLACE 0x0104ec6b
void Face::UpdateAccessibilityText()
{
    if (scale != 100)
        return;
    wchar_t source[57] = L"|62999|Accessibility|Red//Color in the purble guess face";
    wchar_t purpleText[60] = L"|56969|Accessibility|Purple//Color in the purble guess face";
    wchar_t yellowText[60] = L"|60311|Accessibility|Yellow//Color in the purble guess face";
    wchar_t blueText[58] = L"|63619|Accessibility|Blue//Color in the purble guess face";
    wchar_t greenText[59] = L"|45100|Accessibility|Green//Color in the purble guess face";
    wchar_t* noColor =
        LocalizeMessage(L"|44454|Accessibility|no// Used to denote no color is set for a feature i.e. no eyes");
    wchar_t* red = LocalizeMessage(source);
    wchar_t* green = LocalizeMessage(greenText);
    wchar_t* blue = LocalizeMessage(blueText);
    wchar_t* purple = LocalizeMessage(purpleText);
    wchar_t* yellow = LocalizeMessage(yellowText);
    wchar_t* colors[6] = {noColor, red, purple, yellow, blue, green};
    wchar_t* text = 0;
    unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
    if (difficulty == 0)
    {
        text =
            LocalizeMessage(L"|56216|Accessibility|Model head %1 eyes and %2 nose and %3 mouth",
                            colors[featureColors[1] + 1], colors[featureColors[2] + 1], colors[featureColors[3] + 1]);
    }
    else if (difficulty == 1)
    {
        text = LocalizeMessage(L"|63076|Accessibility|Model head %1 hair and %2 eyes and %3 nose and %4 mouth",
                               colors[featureColors[0] + 1], colors[featureColors[1] + 1], colors[featureColors[2] + 1],
                               colors[featureColors[3] + 1]);
    }
    else if (difficulty == 2)
    {
        text = LocalizeMessage(
            L"|56903|Accessibility|Model head %1 hair and %2 accessory and %3 eyes and %4 nose and %5 mouth",
            colors[featureColors[0] + 1], colors[featureColors[4] + 1], colors[featureColors[1] + 1],
            colors[featureColors[2] + 1], colors[featureColors[3] + 1]);
    }
    container->SetAccessDescription(text);
    LocalFree(text);
    LocalFree(noColor);
    LocalFree(red);
    LocalFree(green);
    LocalFree(blue);
    LocalFree(purple);
    LocalFree(yellow);
}
// FUNCTION: PURBLEPLACE 0x0104ee9a
void Face::Clear()
{
    Log(0x80000u, L"Face::Clear()");
    for (unsigned int i = 0; i < 5; ++i)
    {
        if (icons[i])
            icons[i]->Hide();
        icons[i] = 0;
        featureColors[i] = -1;
    }
}
// FUNCTION: PURBLEPLACE 0x0104eed2
void __stdcall Face::ScaleSprite(unsigned int percent, NodeSprite* sprite)
{
    if (sprite && percent < 100)
    {
        NodeBase* node = static_cast<NodeBase*>(sprite);
        node->SetPosition(static_cast<int>(percent * node->x) / 100, node->y);
        node->SetPosition(node->x, static_cast<int>(percent * node->y) / 100);
        node->SetScale(percent);
    }
}
// FUNCTION: PURBLEPLACE 0x0104ef24
bool Face::GetFeatureName(unsigned int color, unsigned int feature, wchar_t* buffer, size_t bufferCount)
{
    if (color >= 5 || feature >= 5)
        return false;
    unsigned int index = feature * 5 + color;
    if (FaceFeatureMultiples[feature][color] > 1)
        swprintf_s(buffer, bufferCount, L"%s%d", FaceFeatureToName[index],
                   g_pBuildAPurbleGame->featureSet->featureVersions[index] + 1);
    else
        swprintf_s(buffer, bufferCount, L"%s", FaceFeatureToName[index]);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104ef9b
int Face::GetFeatureColor(unsigned int feature)
{
    Log(0x80000u, L"Face::GetFeatureColor()::uiFeatureID == %u", feature);
    if (feature >= 5)
        return -1;
    return featureColors[feature];
}

// FUNCTION: PURBLEPLACE 0x0104efce
void Face::GetFeatureColors(int* const colors)
{
    Log(0x80000u, L"Face::CetFeatureColors()::aColors == %d", colors);
    for (unsigned int i = 0; i < 5; ++i)
        colors[i] = featureColors[i];
}

// FUNCTION: PURBLEPLACE 0x0104f006
bool Face::Compare(bool* const features, unsigned int* rightRight, unsigned int* rightWrong, Face* guess)
{
    Log(0x80000u, L"Face::Compare()::paFeatures == %u", features);
    Log(0x80000u, L"Face::Compare()::puiRightColorRightFeature == %u", rightRight);
    Log(0x80000u, L"Face::Compare()::puiRightColorWrongFeature == %u", rightWrong);
    Log(0x80000u, L"Face::Compare()::pGuessFace == %u", guess);
    int counts[5];
    memset(counts, 0, sizeof(counts));
    bool allExact = true;
    for (unsigned int i = 0; i < 5; ++i)
    {
        if (featureColors[i] != -1)
            ++counts[featureColors[i]];
    }
    *rightRight = 0;
    *rightWrong = 0;
    for (unsigned int i = 0; i < 5; ++i)
    {
        int color = guess->featureColors[i];
        if (featureColors[i] == color)
        {
            if (color != -1)
            {
                ++*rightRight;
                --counts[color];
            }
            features[i] = true;
        }
        else
        {
            allExact = false;
            features[i] = false;
        }
    }
    if (!allExact)
    {
        for (unsigned int i = 0; i < 5; ++i)
        {
            int color = guess->featureColors[i];
            if (!features[i] && color != -1)
            {
                if (counts[color] > 0)
                {
                    --counts[color];
                    ++*rightWrong;
                }
            }
        }
    }
    return allExact;
}
// FUNCTION: PURBLEPLACE 0x0104f0fe
__declspec(noinline) NodeBase* Face::GetContainer()
{
    return container;
}

// FUNCTION: PURBLEPLACE 0x0104f102
NodeSprite* Face::GetFeatureIcon(unsigned int index)
{
    if (index < 5 && icons[index])
        return static_cast<NodeSprite*>(icons[index]->icon);
    return 0;
}

// FUNCTION: PURBLEPLACE 0x0104f122
void Face::SetVisibility(bool visible)
{
    container->SetVisible(visible);
}

// FUNCTION: PURBLEPLACE 0x0104f130
void Face::OnWinAnimationDone()
{
    if (winAnimationCount > 0)
        --winAnimationCount;
    else
        Log(0x100000u, L"Face::OnWinAnimationDone() - Win Animation semaphore is zero when it shouldn't be!");
}

// FUNCTION: PURBLEPLACE 0x0104f14e
void Face::OverrideRandomFeature(int feature, int color)
{
    Log(0x100000u, L"Face::OverrideRandomFeature() - feature: %d, color %d", feature, color);
    randomFeatureColors[feature] = color;
}

// FUNCTION: PURBLEPLACE 0x0104f17d
bool Face::ToXml(XmlNode* node)
{
    if (!SerializableData::AppendIntArray(node, L"ActiveColors", featureColors, 5))
    {
        Log(L"Face::ToString()", L"Unable to serialize Face");
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104f1b4
const XmlNode* Face::GetFeaturesNode(const XmlNode* node)
{
    const XmlNode* result = node->XPathElementSearchSingle(L"/Features");
    if (result)
    {
        if (result->GetChildCount())
            return result;
        wchar_t destination[128];
        if (result->GetNodeValue(destination, 0x80))
        {
            result = g_pXmlManager->GetXml(destination);
            if (result)
                return result;
            Log(0x40001u, L"Face::GetFeaturesNode() - Couldn't load the features file.");
        }
        else
        {
            Log(0x40001u, L"Face::GetFeaturesNode() - Couldn't get the features filename.");
        }
    }
    else
    {
        Log(0x40001u, L"Face::GetFeaturesNode() - Couldn't find the <Features> node.");
    }
    return 0;
}
// FUNCTION: PURBLEPLACE 0x0104f23c
void Face::PlayWinAnimation()
{
    Log(0x100000u, L"Face::PlayWinAnimation() - this=%u", this);
    winAnimationCount = 0;
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
    {
        Log(0x100000u, L"Face::PlayWinAnimation() - Bail early, animations are disabled");
        return;
    }
    bool redEye = false;
    for (unsigned int featureIndex = 0; featureIndex < featuresArray.count; ++featureIndex)
    {
        FaceFeatureSprite* sprite = featuresArray.data[featureIndex];
        if (sprite->IsVisible() == true && !wcsncmp(sprite->name, L"RedEye1", 7))
        {
            redEye = true;
            break;
        }
    }
    Array<FaceFeatureSprite*> candidates(16);
    for (int i = 0; i < static_cast<int>(featuresArray.count); ++i)
    {
        FaceFeatureSprite* sprite = featuresArray.data[i];
        bool yellowHair = wcsncmp(sprite->name, L"YellowHair1", 11) == 0;
        if (sprite->IsVisible() == true && (!yellowHair || (yellowHair && !redEye)))
            candidates.Add(sprite);
    }
    if (candidates.count)
    {
        unsigned int choice = rand() % candidates.count;
        winAnimationCount += candidates.data[choice]->PlayWinAnimation();
    }
}
// FUNCTION: PURBLEPLACE 0x0104f36b
void Face::CompleteWinAnimation()
{
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
    {
        Log(0x100000u, L"Face::PlayWinAnimation() - Bail early, animations are disabled");
        return;
    }
    for (unsigned int i = 0; i < featuresArray.count; ++i)
    {
        FaceFeatureSprite* sprite = featuresArray.data[i];
        if (sprite->IsVisible() == true)
            featuresArray.data[i]->CompleteWinAnimation();
    }
    winAnimationCount = 0;
}

// FUNCTION: PURBLEPLACE 0x0104f428
void Face::CleanupTemplate()
{
    for (unsigned int i = 0; i < sprites.count; ++i)
        delete sprites.values[i];
    sprites.RemoveAll(true);
    if (head)
        head->DeleteSelf();
    if (body)
        body->DeleteSelf();
    head = 0;
    body = 0;
    for (int i = 0; i < 5; ++i)
    {
        featureColors[i] = -1;
        icons[i] = 0;
    }
    winAnimationCount = 0;
    featuresArray.RemoveAll();
    featuresArray.FreeExtra();
}

// FUNCTION: PURBLEPLACE 0x0104f499
void Face::SetFeature(FaceFeature* feature)
{
    Log(0x80000u, L"Face::SetFeature()::pFeature == %u", feature);
    unsigned int index = static_cast<unsigned int>(feature->featureType);
    unsigned int color = feature->color;
    wchar_t buffer[128];
    memset(buffer, 0, sizeof(buffer));
    GetFeatureName(index, color, buffer, 0x80);
    FaceFeatureSprite* sprite = 0;
    if (sprites.TryGet(buffer, &sprite))
    {
        FaceFeatureSprite* current = icons[index];
        if (current == sprite)
        {
            current->Hide();
            icons[index] = 0;
            featureColors[index] = -1;
        }
        else
        {
            if (current)
                current->Hide();
            icons[index] = sprite;
            sprite->Show(true);
            featureColors[index] = color;
        }
        UpdateAccessibilityText();
    }
    else
    {
        Log(0x40001u, L"FaceSet::SetFeature(): Couldn't find the sprite named: %s", buffer);
    }
}
// FUNCTION: PURBLEPLACE 0x0104f598
void Face::SetFeatureColors(int* const colors)
{
    Log(0x80000u, L"Face::SetFeatureColors()::aColors == %d", colors);
    Clear();
    for (unsigned int index = 0; index < 5; ++index)
    {
        int color = colors[index];
        if (color == -1)
        {
            if (icons[index])
                icons[index]->Hide();
            icons[index] = 0;
            featureColors[index] = -1;
            continue;
        }
        wchar_t buffer[128];
        memset(buffer, 0, sizeof(buffer));
        GetFeatureName(index, color, buffer, 0x80);
        FaceFeatureSprite* sprite = 0;
        if (sprites.TryGet(buffer, &sprite))
        {
            icons[index] = sprite;
            sprite->Show(false);
            featureColors[index] = color;
        }
        else
        {
            Log(0x40001u, L"FaceSet::SetFeature(): Couldn't find the sprite named: %s", buffer);
        }
    }
    UpdateAccessibilityText();
}
// FUNCTION: PURBLEPLACE 0x0104f6bd
void Face::GenerateRandom(unsigned int colorCount, unsigned int featureCount)
{
    Log(0x80000u, L"Face::GenerateRandom()::uiNumColors == %u", colorCount);
    Log(0x80000u, L"Face::GenerateRandom()::uiNumFeatures == %u", featureCount);
    int chosen[5];
    for (unsigned int i = 0; i < 5; ++i)
    {
        bool useFeature = featureCount == 5 || (featureCount == 4 && i < 4) || (featureCount == 3 && i > 0 && i < 4);
        if (!useFeature)
        {
            chosen[i] = -1;
            continue;
        }
        int value = randomFeatureColors[i];
        if (value == -1)
        {
            chosen[i] = rand() % colorCount;
        }
        else
        {
            randomFeatureColors[i] = -1;
            chosen[i] = value;
        }
    }
    SetFeatureColors(chosen);
}
// FUNCTION: PURBLEPLACE 0x0104f754
bool Face::FromXml(const XmlNode* node)
{
    XmlNode* colorsNode = const_cast<XmlNode*>(node->XPathElementSearchSingle(L"/ActiveColors"));
    if (!colorsNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Face::FromXml", L"Missing <ActiveColors> node ");
        return false;
    }
    int colors[5];
    if (!SerializableData::FillIntArray(colorsNode, colors, 5))
    {
        Log(L"Face::ToString()", L"Unable to allocate save buffer");
        return false;
    }
    for (unsigned int i = 0; i < 5; ++i)
    {
        if (colors[i] < -1 || colors[i] > 4)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"Face::FromString", L"Malformed color");
            return false;
        }
    }
    SetFeatureColors(colors);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104f7e8
void Face::Cleanup()
{
    CleanupTemplate();
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x0104f804
FaceFeatureSprite* Face::CreateFeature(const wchar_t* name, const XmlNode* node)
{
    if (!name || !node)
        return 0;
    FaceFeatureSprite* sprite = new FaceFeatureSprite();
    if (!sprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Face::SetTemplate", L"Unable to create feature sprite");
        Cleanup();
        return 0;
    }
    if (!sprite->Init(node, this))
    {
        Log(0x40001u, L"Face::SetTemplate(): Failed to init the FaceFeatureSprite: %s", name);
        delete sprite;
        return 0;
    }
    sprite->Hide();
    return sprite;
}
void Face::HandleEvent(Event* event)
{
    (void)event;
}

// FUNCTION: PURBLEPLACE 0x0104f8f5
bool Face::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    scale = static_cast<int>(node->GetXmlUInt(L"/Scale", 0x64));
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Face::Init", L"Couldn't create the face container.");
        Cleanup();
        return false;
    }
    if (scale == 100)
    {
        container->SetAccessible(true, 0x28);
        wchar_t* text = LocalizeMessage(L"|45031|Accessibility|Model Head");
        container->SetAccessName(text);
        LocalFree(text);
        UpdateAccessibilityText();
    }
    winAnimationCount = 0;
    PurblePlaceUILoader::SetNodePos(node, container);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104f9a5
bool Face::SetTemplate(const XmlNode* node)
{
    if (!node)
        return false;
    CleanupTemplate();
    winAnimationCount = 0;
    inflateAnimation = 0;
    wchar_t source[128];
    memset(source, 0, sizeof(source));
    if (scale == 100 && node->GetXmlString(source, 0x80, L"/InflateAnimation") == true)
    {
        unsigned int animation = ResourceAnimation::Create(source, static_cast<unsigned int>(wcslen(source)) + 1);
        inflateAnimation = animation;
        if (!animation)
        {
            Log(0x40001u, L"Face::SetTemplate() - Unable to load the inflate animation");
            Cleanup();
            return false;
        }
    }
    const XmlNode* featuresNode = GetFeaturesNode(node);
    if (!featuresNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Face::SetTemplate", L"Missing Feature xml node");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < featuresNode->GetChildCount(); ++i)
    {
        const XmlNode* child = featuresNode->GetChild(i);
        wchar_t destination[128];
        memset(destination, 0, sizeof(destination));
        if (!child->GetNodeName(destination, 0x80))
        {
            Log(0x40001u, L"Face:SetTemplate() - Missing feature name");
            Cleanup();
            return false;
        }
        if (!wcscmp(destination, L"Head"))
        {
            NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(child, container, 0);
            head = graphic;
            if (!graphic)
            {
                Log(0x40001u, ConUI::loaderErrorFormat, L"Face::SetTemplate", L"Unable to create the head node");
                Cleanup();
                return false;
            }
            ScaleSprite(static_cast<unsigned int>(scale), graphic);
        }
        else if (!wcscmp(destination, L"Body"))
        {
            NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(child, container, 0);
            body = graphic;
            if (!graphic)
            {
                Log(0x40001u, ConUI::loaderErrorFormat, L"Face::SetTemplate", L"Unable to create the body node");
                Cleanup();
                return false;
            }
            ScaleSprite(static_cast<unsigned int>(scale), graphic);
        }
        else
        {
            FaceFeatureSprite* feature = CreateFeature(destination, child);
            if (!feature)
            {
                Log(0x40001u, ConUI::loaderErrorFormat, L"Face::SetTemplate",
                    L"Failed to create a face feature sprite");
                Cleanup();
                return false;
            }
            sprites.Add(destination, feature);
            if (feature->HasWinAnimation() == true)
                featuresArray.Add(feature);
        }
    }
    unsigned int width = 0;
    unsigned int height = 0;
    head->GetLayoutSize(&width, &height);
    container->SetSize(width, height);
    return true;
}
