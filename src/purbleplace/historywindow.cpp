#include "widgets_internal.h"

struct HistoryGuess
{
    unsigned int index;
    unsigned int exactMatches;
    unsigned int colorMatches;
    int colors[5];
};

// FUNCTION: PURBLEPLACE 0x01052b31
void HistoryWindow::SetGhosted(NodeButton* button, bool ghosted)
{
    if (ghosted == true)
    {
        button->SetAlpha(32);
        button->interactive = false;
        button->SetAccessible(false, button->GetAccessRole());
    }
    else
    {
        button->SetAlpha(255);
        button->interactive = true;
        button->SetAccessible(true, button->GetAccessRole());
    }
}
// FUNCTION: PURBLEPLACE 0x01052bbc
void HistoryWindow::UpdateSlots()
{
    Log(0x200000u, L"HistoryWindow::UpdateSlots()");
    unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
    for (unsigned int index = 0; index < slots.count; ++index)
    {
        HistorySlotWidget* slot = reinterpret_cast<HistorySlotWidget*>(slots.data[index]);
        unsigned int guessNumber = index + firstVisibleGuess;

        unsigned int maxFrame = static_cast<NodeSprite*>(slot->node04)->GetCurrentMaxFrames() - 1;
        switch (difficulty)
        {
        case 0:
            static_cast<NodeSprite*>(slot->node04)->SetCurrentFrame(0);
            break;
        case 1:
            static_cast<NodeSprite*>(slot->node04)
                ->SetCurrentFrame(guessNumber * maxFrame / g_pBuildAPurbleGame->constants->maxGuessesINT);
            break;
        case 2:
            static_cast<NodeSprite*>(slot->node04)
                ->SetCurrentFrame(guessNumber * maxFrame / g_pBuildAPurbleGame->constants->maxGuessesADV);
            break;
        }
        if (guessNumber < guesses.count)
        {
            HistoryGuess* entry = reinterpret_cast<HistoryGuess*>(guesses.data[guessNumber]);
            slot->SetContentsVisible(true);
            (static_cast<NodeSprite*>(slot->first))->SetCurrentFrame(entry->exactMatches);
            (static_cast<NodeSprite*>(slot->second))->SetCurrentFrame(entry->colorMatches);
            slot->second->SetVisible(difficulty == 2);
            slot->face->SetFeatureColors(entry->colors);
            slot->node00->SetAccessible(true, 0x28u);
            wchar_t* name = LocalizeMessage(L"|41378|Accessibility|Guess Number %1!d!", guessNumber + 1);
            slot->node00->SetAccessName(name);
            LocalFree(name);
            int colors[5];
            slot->face->GetFeatureColors(colors);
            wchar_t* strings[25];
            strings[0] = LocalizeMessage(L"|61830|Accessibility|Red hair");
            strings[1] = LocalizeMessage(L"|45926|Accessibility|Red eyes");
            strings[2] = LocalizeMessage(L"|45783|Accessibility|Red nose");
            strings[3] = LocalizeMessage(L"|45749|Accessibility|Red mouth");
            strings[4] = LocalizeMessage(L"|50059|Accessibility|Red accessory");
            strings[5] = LocalizeMessage(L"|52857|Accessibility|Purple hair");
            strings[6] = LocalizeMessage(L"|47139|Accessibility|Purple eyes");
            strings[7] = LocalizeMessage(L"|41593|Accessibility|Purple nose");
            strings[8] = LocalizeMessage(L"|59959|Accessibility|Purple mouth");
            strings[9] = LocalizeMessage(L"|63859|Accessibility|Purple accessory");
            strings[10] = LocalizeMessage(L"|62821|Accessibility|Yellow hair");
            strings[11] = LocalizeMessage(L"|47455|Accessibility|Yellow eyes");
            strings[12] = LocalizeMessage(L"|47169|Accessibility|Yellow nose");
            strings[13] = LocalizeMessage(L"|63368|Accessibility|Yellow mouth");
            strings[14] = LocalizeMessage(L"|58083|Accessibility|Yellow accessory");
            strings[15] = LocalizeMessage(L"|56193|Accessibility|Blue hair");
            strings[16] = LocalizeMessage(L"|60618|Accessibility|Blue eyes");
            strings[17] = LocalizeMessage(L"|55091|Accessibility|Blue nose");
            strings[18] = LocalizeMessage(L"|48655|Accessibility|Blue mouth");
            strings[19] = LocalizeMessage(L"|50477|Accessibility|Blue accessory");
            strings[20] = LocalizeMessage(L"|50452|Accessibility|Green hair");
            strings[21] = LocalizeMessage(L"|64850|Accessibility|Green eyes");
            strings[22] = LocalizeMessage(L"|46188|Accessibility|Green nose");
            strings[23] = LocalizeMessage(L"|59134|Accessibility|Green mouth");
            strings[24] = LocalizeMessage(L"|45481|Accessibility|Green accessory");
            wchar_t* description;
            switch (g_pBuildAPurbleGame->GetGameDifficulty())
            {
            case 0:
                description = LocalizeMessage(
                    L"|53428|Accessibility|Guess %1!d! %2 and %3 and %4 got %5!d! correct color correct feature %6!d! correct color wrong feature//History Window - beginner",
                    guessNumber + 1, strings[5 * colors[1] + 1], strings[5 * colors[2] + 2], strings[5 * colors[3] + 3],
                    entry->exactMatches, entry->colorMatches);
                break;
            case 1:
                description = LocalizeMessage(
                    L"|63576|Accessibility|Guess %1!d! %7 and %2 and %3 and %4 got %5!d! correct color correct feature %6!d! correct color wrong feature//History Window - intermediate",
                    guessNumber + 1, strings[5 * colors[1] + 1], strings[5 * colors[2] + 2], strings[5 * colors[3] + 3],
                    entry->exactMatches, entry->colorMatches, strings[5 * colors[0]]);
                break;
            case 2:
                description = LocalizeMessage(
                    L"|51315|Accessibility|Guess %1!d! %7 and %8 and %2 and %3 and %4 got %5!d! correct color correct feature %6!d! correct color wrong feature//History Window - expert",
                    guessNumber + 1, strings[5 * colors[1] + 1], strings[5 * colors[2] + 2], strings[5 * colors[3] + 3],
                    entry->exactMatches, entry->colorMatches, strings[5 * colors[0]], strings[5 * colors[4] + 4]);
                break;
            default:
                description = 0;
                break;
            }
            slot->node00->SetAccessDescription(description);
            LocalFree(description);
            for (unsigned int color = 0; color < 5; ++color)
                for (unsigned int feature = 0; feature < 5; ++feature)
                    LocalFree(strings[5 * color + feature]);
        }
        else
        {
            slot->SetContentsVisible(false);
            slot->node00->SetAccessible(false, 0x28u);
        }
    }
    if (guesses.count <= 6)
    {
        SetGhosted(previousButton, true);
        SetGhosted(nextButton, true);
    }
    else if (firstVisibleGuess == 0)
    {
        SetGhosted(previousButton, true);
        SetGhosted(nextButton, false);
    }
    else if (firstVisibleGuess + 6u >= guesses.count)
    {
        SetGhosted(previousButton, false);
        SetGhosted(nextButton, true);
    }
    else
    {
        SetGhosted(previousButton, false);
        SetGhosted(nextButton, false);
    }
}

// FUNCTION: PURBLEPLACE 0x01052fea
void HistoryWindow::AddEntry(unsigned int exactMatches, unsigned int colorMatches, int* const colors)
{
    Log(0x200000u, L"HistoryWindow::AddEntry()::uiRCRF == %u", exactMatches);
    Log(0x200000u, L"HistoryWindow::AddEntry()::uiRCWF == %u", colorMatches);
    Log(0x200000u, L"HistoryWindow::AddEntry()::aFeatureColors == %u", colors);
    HistoryGuess* entry = new HistoryGuess();
    entry->index = guesses.count;
    entry->exactMatches = exactMatches;
    entry->colorMatches = colorMatches;
    for (unsigned int i = 0; i < 5; ++i)
        entry->colors[i] = colors[i];
    guesses.Add(reinterpret_cast<XmlNode*>(entry));
    unsigned int guessCount = guesses.count;
    unsigned int slotCount = slots.count;
    if (guessCount > slotCount)
        firstVisibleGuess = guessCount - slotCount;
    UpdateSlots();
}
// FUNCTION: PURBLEPLACE 0x0105308b
unsigned int HistoryWindow::HasMadeGuess(int* const colors)
{
    for (unsigned int i = 0; i < guesses.count; ++i)
    {
        const HistoryGuess* guess = reinterpret_cast<const HistoryGuess*>(guesses.data[i]);
        bool matches = true;
        for (unsigned int feature = 0; feature < 5; ++feature)
        {
            if (guess->colors[feature] != colors[feature])
            {
                matches = false;
                break;
            }
        }
        if (matches)
            return i + 1;
    }
    return 0;
}

// FUNCTION: PURBLEPLACE 0x010530d6
void HistoryWindow::SlideLeft()
{
    Log(0x200000u, L"HistoryWindow::SlideLeft()");
    if (static_cast<unsigned int>(firstVisibleGuess) > 0)
    {
        --firstVisibleGuess;
        UpdateSlots();
    }
}

// FUNCTION: PURBLEPLACE 0x01053101
void HistoryWindow::SlideRight()
{
    Log(0x200000u, L"HistoryWindow::SlideRight()");
    if (static_cast<unsigned int>(firstVisibleGuess) < guesses.count - slots.count)
    {
        ++firstVisibleGuess;
        UpdateSlots();
    }
}

// FUNCTION: PURBLEPLACE 0x01053132
bool HistoryWindow::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"HistoryWindow");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml", L"Unable to create root history window node");
        return false;
    }
    for (unsigned int i = 0; i < guesses.count; ++i)
    {
        HistoryGuess* guess = reinterpret_cast<HistoryGuess*>(guesses.data[i]);
        XmlNode* guessNode = SerializableData::AppendEmptyNode(root, L"Guess");
        if (!guessNode)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml", L"Unable to create guess node");
            return false;
        }
        if (!SerializableData::AppendUInt(guessNode, L"GuessNumber", guess->index))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml", L"Unable to write the guess number");
            return false;
        }
        if (!SerializableData::AppendUInt(guessNode, L"RCRF", guess->exactMatches))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml", L"Unable to write the RCRF number");
            return false;
        }
        if (!SerializableData::AppendUInt(guessNode, L"RCWF", guess->colorMatches))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml", L"Unable to write the RCWF number");
            return false;
        }
        if (!SerializableData::AppendIntArray(guessNode, L"FeatureColors", guess->colors, 5u))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::ToXml",
                L"Unable to write the feature colors array");
            return false;
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105322d
void HistoryWindow::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::ButtonClick:
    {
        NodeBase* button = static_cast<Event_ButtonClick*>(event)->button;
        if (button == previousButton)
        {
            GameAudio::PlaySoundProto(4, false, 0);
            SlideLeft();
        }
        else if (button == nextButton)
        {
            GameAudio::PlaySoundProto(5, false, 0);
            SlideRight();
        }
        break;
    }
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        NodeBase* guess = g_pBuildAPurbleGame->guessButton->button;
        NodeBase* lock = g_pBuildAPurbleGame->lockNode;
        unsigned int index = static_cast<unsigned int>(-1);
        if (tab->shiftHeld == true)
        {
            if (tab->sender == previousButton)
                index = guess->GetTabIndex();
            else if (tab->sender == nextButton)
            {
                if (previousButton->alpha == 255)
                    index = previousButton->GetTabIndex();
                else
                    index = guess->GetTabIndex();
            }
        }
        else
        {
            if (tab->sender == previousButton)
            {
                if (nextButton->alpha == 255)
                    index = nextButton->GetTabIndex();
                else
                    index = lock->GetTabIndex();
            }
            else if (tab->sender == nextButton)
            {
                index = lock->GetTabIndex();
            }
        }
        tab->tabIndex = index;
        break;
    }
    }
}

// FUNCTION: PURBLEPLACE 0x010532e6
void HistoryWindow::Cleanup()
{
    for (unsigned int i = 0; i < guesses.count; ++i)
    {
        delete reinterpret_cast<HistoryGuess*>(guesses.data[i]);
        guesses.data[i] = 0;
    }
    guesses.count = 0;
    guesses.FreeExtra();
    for (unsigned int j = 0; j < slots.count; ++j)
    {
        HistorySlotWidget* slot = reinterpret_cast<HistorySlotWidget*>(slots.data[j]);
        if (slot)
            delete slot;
    }
    slots.count = 0;
    slots.FreeExtra();
    if (previousButton)
    {
        previousButton->DeleteSelf();
        previousButton = 0;
    }
    if (nextButton)
    {
        nextButton->DeleteSelf();
        nextButton = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01053374
bool HistoryWindow::SetFaceTemplate(const XmlNode* node)
{
    for (unsigned int i = 0; i < slots.count; ++i)
    {
        HistorySlotWidget** slot = &(reinterpret_cast<HistorySlotWidget**>(slots.data))[i];
        if (!*slot)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::SetFaceTemplate", L"Missing HistorySlot Info");
            Cleanup();
            return false;
        }
        if (!(*slot)->SetFaceTemplate(node))
        {
            Log(0x200000u, L"HistoryWindow::SetFaceTemplate() - Unable to apply face template to slot %u", i);
            return false;
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010533e7
void HistoryWindow::ClearHistory()
{
    Log(0x200000u, L"HistoryWindow::ClearHistory()");
    firstVisibleGuess = 0;
    for (unsigned int i = 0; i < guesses.count; ++i)
    {
        delete reinterpret_cast<HistoryGuess*>(guesses.data[i]);
        guesses.data[i] = 0;
    }
    guesses.count = 0;
    guesses.FreeExtra();
    for (unsigned int j = 0; j < slots.count; ++j)
        (reinterpret_cast<HistorySlotWidget*>(slots.data[j]))->SetContentsVisible(false);
    if (previousButton)
    {
        NodeButton* button = previousButton;
        SetGhosted(button, true);
    }
    if (nextButton)
    {
        NodeButton* button = nextButton;
        SetGhosted(button, true);
    }
    UpdateSlots();
}

// FUNCTION: PURBLEPLACE 0x01053473
bool HistoryWindow::FromXml(const XmlNode* node)
{
    ClearHistory();
    unsigned int maxGuesses = g_pBuildAPurbleGame->GetMaxGuesses();
    const XmlNode* root = node->XPathElementSearchSingle(L"/HistoryWindow");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BuildAPurbleGame::LoadGameState()",
            L"Can't find <HistoryWindow> node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** list = root->XPathElementSearch(L"/Guess", &count);
    if (!list || !count)
    {
        delete[] list;
        return true;
    }
    if (count > maxGuesses)
    {
        Log(0x40001u, L"HistoryWindow::FromString() - Number of entried in the history window exceeds limit.");
        delete[] list;
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int rcrf = list[i]->GetXmlUInt(L"/RCRF", 0xffffffff);
        unsigned int rcwf = list[i]->GetXmlUInt(L"/RCWF", 0xffffffff);
        if (rcrf > 5)
        {
            Log(0x40001u, L"HistoryWindow::FromString() - Malformed RCRF count.");
            delete[] list;
            return false;
        }
        if (rcwf > 5)
        {
            Log(0x40001u, L"HistoryWindow::FromString() - Malformed RCWF count.");
            delete[] list;
            return false;
        }
        const XmlNode* colorNode = list[i]->XPathElementSearchSingle(L"/FeatureColors");
        if (!colorNode)
        {
            Log(0x40001u, L"HistoryWindow::FromString() - Missing feature color array");
            delete[] list;
            return false;
        }
        int colors[5];
        if (!SerializableData::FillIntArray(colorNode, colors, 5u))
        {
            Log(0x40001u, L"HistoryWindow::FromString() - Malformed feature color array");
            delete[] list;
            return false;
        }
        for (unsigned int j = 0; j < 5; ++j)
        {
            if (colors[j] < -1 || colors[j] >= 5)
            {
                Log(0x40001u, L"HistoryWindow::FromString() - Malformed feature color array");
                delete[] list;
                return false;
            }
        }
        AddEntry(rcrf, rcwf, colors);
    }
    delete[] list;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105360b
bool HistoryWindow::Init(const XmlNode* node, NodeBase* parent)
{
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::Init",
            L"Unable to get the <Desc> node for the history window");
        Cleanup();
        return false;
    }
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    int x = node->GetXmlInt(L"/X", 0);
    container->SetPosition(x, container->y);
    int y = node->GetXmlInt(L"/Y", 0);
    container->SetPosition(container->x, y);
    unsigned int width = desc->GetXmlUInt(ConUI::pathWidth, 0);
    container->SetSize(width, container->height);
    unsigned int height = desc->GetXmlUInt(L"/Height", 0);
    container->SetSize(container->width, height);
    container->SetAccessible(true, 0x10u);
    container->SetAccessName(L"|48634|Accessibility|History Window");
    container->SetAccessDescription(L"|48634|Accessibility|History Window");
    SortedListW<void*> widgets(0x10);
    if (!PurblePlaceUILoader::LoadWidgets(desc, container, &widgets, BuildAPurbleUILoader::LoadCustomWidget))
    {
        Log(0x40001u, L"HistoryWindow::Init() - Failed to load widgets from xml");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < 6; ++i)
    {
        void* widget = 0;
        wchar_t buffer[128];
        _snwprintf_s(buffer, 0x80u, 0x80u, L"HistorySlot%d", i);
        widgets.TryGet(buffer, &widget);
        HistorySlotWidget* slot = static_cast<HistorySlotWidget*>(widget);
        if (!slot)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::InitHistoryWindow", L"Missing HistorySlot Info");
            Cleanup();
            return false;
        }
        container->ImportNode(slot->node00);
        slot->node00->SetPosition(slot->node00->x - container->x, slot->node00->y);
        slot->node00->SetPosition(slot->node00->x, slot->node00->y - container->y);
        slots.Add(reinterpret_cast<XmlNode*>(slot));
    }
    previousButton = PurblePlaceUILoader::BindButton(&widgets, L"LeftHistoryButton", this);
    if (!previousButton)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::LoadGameUI", L"Didn't find the Left History button.");
        Cleanup();
        return false;
    }
    container->ImportNode(previousButton);
    nextButton = PurblePlaceUILoader::BindButton(&widgets, L"RightHistoryButton", this);
    if (!nextButton)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"HistoryWindow::LoadGameUI", L"Didn't find the Right History button.");
        Cleanup();
        return false;
    }
    container->ImportNode(nextButton);
    previousButton->SetPosition(previousButton->x - container->x, previousButton->y);
    previousButton->SetPosition(previousButton->x, previousButton->y - container->y);
    nextButton->SetPosition(nextButton->x - container->x, nextButton->y);
    nextButton->SetPosition(nextButton->x, nextButton->y - container->y);
    previousButton->SetAccessDefaultAction(L"|44120|Accessibility|Scroll Left");
    nextButton->SetAccessDefaultAction(L"|60265|Accessibility|Scroll Right");
    previousButton->tabStop = true;
    nextButton->tabStop = true;
    return true;
}
