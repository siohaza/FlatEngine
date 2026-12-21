#include "../runtime/oberlib/dialog.h"
#include "timer.h"
#include "engine.h"
#include "tips.h"
#include "nodebase.h"
#include "handlers.h"
#include "comfycakes.h"
#include "buildapurble.h"
#include "widgets.h"
#include "../runtime/oberlib/logging.h"
#include "concentration.h"
#include "concentrationui.h"
#include "conrounddata.h"
#include <stdarg.h>

#pragma intrinsic(wcscmp, wcslen)

namespace ConUI
{
extern const wchar_t loaderErrorFormat[];
extern const wchar_t baseNodeType[];
}

// GLOBAL: PURBLEPLACE 0x0100e948
const float g_tipDelay = 30.0f;

// GLOBAL: PURBLEPLACE 0x010067f8
const wchar_t g_BAPHintNames[65][32] = {
    L"PosHintEyesGeneric1",      L"PosHintEyesGeneric2",      L"PosHintEyesGeneric3",      L"PosHintEyesRed",
    L"PosHintEyesPurple",        L"PosHintEyesYellow",        L"PosHintEyesBlue",          L"PosHintEyesGreen",
    L"PosHintNoseGeneric1",      L"PosHintNoseGeneric2",      L"PosHintNoseGeneric3",      L"PosHintNoseRed",
    L"PosHintNosePurple",        L"PosHintNoseYellow",        L"PosHintNoseBlue",          L"PosHintNoseGreen",
    L"PosHintMouthGeneric1",     L"PosHintMouthGeneric2",     L"PosHintMouthGeneric3",     L"PosHintMouthRed",
    L"PosHintMouthPurple",       L"PosHintMouthYellow",       L"PosHintMouthBlue",         L"PosHintMouthGreen",
    L"PosHintHairGeneric1",      L"PosHintHairGeneric2",      L"PosHintHairGeneric3",      L"PosHintHairRed",
    L"PosHintHairPurple",        L"PosHintHairYellow",        L"PosHintHairBlue",          L"PosHintHairGreen",
    L"PosHintAccessoryGeneric1", L"PosHintAccessoryGeneric2", L"PosHintAccessoryGeneric3", L"PosHintAccessoryRed",
    L"PosHintAccessoryPurple",   L"PosHintAccessoryYellow",   L"PosHintAccessoryBlue",     L"PosHintAccessoryGreen",
    L"RCWFHintEyesRed",          L"RCWFHintEyesPurple",       L"RCWFHintEyesYellow",       L"RCWFHintEyesBlue",
    L"RCWFHintEyesGreen",        L"RCWFHintNoseRed",          L"RCWFHintNosePurple",       L"RCWFHintNoseYellow",
    L"RCWFHintNoseBlue",         L"RCWFHintNoseGreen",        L"RCWFHintMouthRed",         L"RCWFHintMouthPurple",
    L"RCWFHintMouthYellow",      L"RCWFHintMouthBlue",        L"RCWFHintMouthGreen",       L"RCWFHintHairRed",
    L"RCWFHintHairPurple",       L"RCWFHintHairYellow",       L"RCWFHintHairBlue",         L"RCWFHintHairGreen",
    L"RCWFHintAccessoryRed",     L"RCWFHintAccessoryPurple",  L"RCWFHintAccessoryYellow",  L"RCWFHintAccessoryBlue",
    L"RCWFHintAccessoryGreen",
};

// FUNCTION: PURBLEPLACE 0x0103b460
__declspec(noinline) BAPTipManager::QueuedTip::QueuedTip()
{
    x = 0;
    y = 0;
    disableAfterShow = false;
    disableRollover = false;
    sprite = 0;
    text = 0;
    callback = 0;
    data = 0;
}

// FUNCTION: PURBLEPLACE 0x0103b4a6
bool BAPTipManager::GetIsTipActive()
{
    return tipManager->tipActive != 0;
}

// FUNCTION: PURBLEPLACE 0x0103b4b4
void BAPTipManager::MoveToFront()
{
    if (overlayNode)
        overlayNode->MoveToFront();
}

// FUNCTION: PURBLEPLACE 0x0103b4c1
void BAPTipManager::HideTip()
{
    tipManager->HideTip(false);
}

// FUNCTION: PURBLEPLACE 0x0103b4cc
void BAPTipManager::ShowAlreadyMadeGuessTip(unsigned int guessNumber)
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        int posX = 0;
        int posY = 0;
        node->GetLayoutLocation(&posX, &posY);
        posX += node->width / -3;
        tipManager->ShowTipIfEnabledAtLoc(L"AlreadyMadeGuess", false, posX, posY, 0, true);
    }
}

// FUNCTION: PURBLEPLACE 0x0103b534
void __stdcall BAPTipManager::OnFaceFeatureCheckBoxTip(QueuedTip* tip)
{
    if (tip)
    {
        FaceFeatureCheckBox* checkBox = static_cast<FaceFeatureCheckBox*>(tip->data);
        if (checkBox)
            checkBox->SetHilight(1);
    }
}
// FUNCTION: PURBLEPLACE 0x0103b552
bool BAPTipManager::FromXml(const XmlNode* node)
{
    const XmlNode* disabled = node->XPathElementSearchSingle(L"/TipManager/DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::FromXml", L"Missing the disabled tips node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** list = disabled->XPathElementSearch(L"/TipID", &count);
    unsigned int i = 0;
    wchar_t* value = 0;
    while (i < count)
    {
        value = list[i]->GetNodeValue();
        if (value)
            tipManager->ToggleTipEnabled(value, false);
        delete[] value;
        ++i;
    }
    delete[] list;
    tipManager->ToggleTipEnabled(L"GreenCheckTip", true);
    tipManager->ToggleTipEnabled(L"RedXTip", true);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103b622
__declspec(noinline) void BAPTipManager::ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y,
                                                       bool disableAfterShow, bool disableRollover, NodeSprite* sprite)
{
    if (sprite)
    {
        (static_cast<NodeBase*>(sprite))->SetVisible(true);
        sprite->SetAlpha(255);
    }
    int posX = 0;
    int posY = 0;
    parent->GetLayoutLocation(&posX, &posY);
    posX += x;
    posY += y;
    tipManager->ShowTipIfEnabledAtLoc(name, disableAfterShow, posX, posY, sprite, true);
    if (disableRollover)
        tipManager->SetRolloverDisabled();
}

// FUNCTION: PURBLEPLACE 0x0103b69c
void BAPTipManager::DestroyLastTip()
{
    tipManager->DestroyLastTip();
}

// FUNCTION: PURBLEPLACE 0x0103b6a4
BAPTipManager::BAPTipManager() : hasSetFeature(false), hintCycleIndex(0), tipManager(0), overlayNode(0)
{
    ZeroMemory(featureFlags, sizeof featureFlags);
}

// GLOBAL: PURBLEPLACE 0x01007c10
wchar_t tipFewGuessesLeft[] = L"FewGuessesLeft";

// GLOBAL: PURBLEPLACE 0x01007c30
wchar_t tipSwappedColors[] = L"SwappedColors";

// GLOBAL: PURBLEPLACE 0x01007c4c
wchar_t tipNoGuessesMade[] = L"NoGuessesMade";

// GLOBAL: PURBLEPLACE 0x01007c68
wchar_t tipAlreadySelected[] = L"AlreadySelected";

// GLOBAL: PURBLEPLACE 0x01007f00
wchar_t tipRightLockedFeatureHair[] = L"RightLockedFeatureHair";

// GLOBAL: PURBLEPLACE 0x01007ec8
wchar_t tipRightLockedFeatureAccessory[] = L"RightLockedFeatureAccessory";

// GLOBAL: PURBLEPLACE 0x01007e98
wchar_t tipRightLockedFeatureEyes[] = L"RightLockedFeatureEyes";

// GLOBAL: PURBLEPLACE 0x01007e68
wchar_t tipRightLockedFeatureNose[] = L"RightLockedFeatureNose";

// GLOBAL: PURBLEPLACE 0x01007e38
wchar_t tipRightLockedFeatureMouth[] = L"RightLockedFeatureMouth";

// FUNCTION: PURBLEPLACE 0x0103b6da
void BAPTipManager::ShowStartGameTip()
{
    if (g_pPurblePlaceManager->settings->showTips && g_pBuildAPurbleGame->showStartTip)
    {
        wchar_t firstTips[3][16] = {L"GameStartBEG", L"GameStartINT", L"GameStartADV"};
        wchar_t* first = firstTips[g_pBuildAPurbleGame->GetGameDifficulty()];
        wchar_t nextTips[3][32] = {L"GameStartNext", L"GameStartNextADV", L"GameStartNextADV"};
        wchar_t* next = nextTips[g_pBuildAPurbleGame->GetGameDifficulty()];
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        int width = node->width;
        if (tipManager->IsTipEnabled(first) == true)
            ShowSimpleTip(node, first, width, 0, true, false, 0);
        else
            ShowSimpleTip(node, next, width, 0, false, false, 0);
        g_pBuildAPurbleGame->showStartTip = false;
    }
}

// FUNCTION: PURBLEPLACE 0x0103b841
void BAPTipManager::ShowColorCountTip(const wchar_t* name, unsigned int count)
{
    if (g_pPurblePlaceManager->settings->showTips == true)
    {
        wchar_t suffix[5][6] = {L"One", L"Two", L"Three", L"Four", L"Five"};
        unsigned int index = count - 1;
        if (index <= 4)
        {
            wchar_t destination[128];
            destination[0] = 0;
            memset(&destination[1], 0, sizeof(destination) - sizeof(wchar_t));
            wcsncat_s(destination, 0x80u, name, wcslen(name));
            const wchar_t* suffixText = suffix[index];
            wcsncat_s(destination, 0x80u, suffixText, wcslen(suffixText));
            NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
            ShowSimpleTip(node, destination, node->width / -3, 0, false, false, 0);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103b999
void BAPTipManager::ShowMissingSelectionTip()
{
    NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
    int x = node->width / -3;
    const wchar_t* tip;
    if (g_pBuildAPurbleGame->featureSet->AreNoFeaturesSelected() == true)
    {
        if (rand() % 2 == 0)
            tip = L"MissingAll1";
        else
            tip = L"MissingAll2";
    }
    else if (!g_pBuildAPurbleGame->featureSet->IsFeatureSelected(1))
    {
        tip = L"MissingEyes";
    }
    else if (!g_pBuildAPurbleGame->featureSet->IsFeatureSelected(2))
    {
        tip = L"MissingNose";
    }
    else if (!g_pBuildAPurbleGame->featureSet->IsFeatureSelected(3))
    {
        tip = L"MissingMouth";
    }
    else if (!g_pBuildAPurbleGame->featureSet->IsFeatureSelected(0))
    {
        tip = L"MissingHair";
    }
    else if (!g_pBuildAPurbleGame->featureSet->IsFeatureSelected(4))
    {
        tip = L"MissingAccessory";
    }
    else
    {
        Log(0x40001u, L"BAPTipManager::ShowMissingSelectionTip() - Can't decide what feature is missing");
        return;
    }
    ShowSimpleTip(node, tip, x, 0, false, false, 0);
}
// FUNCTION: PURBLEPLACE 0x0103ba96
void BAPTipManager::ShowFewGuessesLeftTip()
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        ShowSimpleTip(node, tipFewGuessesLeft, 0, 0, false, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0103bac0
void BAPTipManager::ShowSwappedColorsTip()
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        ShowSimpleTip(node, tipSwappedColors, static_cast<int>(node->width) / -3, -25, false, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0103bafa
void BAPTipManager::ShowNoGuessesMadeTip(bool force)
{
    if (g_pPurblePlaceManager->settings->showTips || force)
    {
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        ShowSimpleTip(node, tipNoGuessesMade, static_cast<int>(node->width) / -3, 0, false, force, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0103bb42
void BAPTipManager::ShowAlreadySelectedTip()
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
        ShowSimpleTip(node, tipAlreadySelected, static_cast<int>(node->width) / -3, 0, false, false, 0);
    }
}

// GLOBAL: PURBLEPLACE 0x01007ff8
wchar_t tipWrongLockedFeatureHair[] = L"WrongLockedFeatureHair";

// GLOBAL: PURBLEPLACE 0x01007fc0
wchar_t tipWrongLockedFeatureAccessory[] = L"WrongLockedFeatureAccessory";

// GLOBAL: PURBLEPLACE 0x01007f90
wchar_t tipWrongLockedFeatureEyes[] = L"WrongLockedFeatureEyes";

// GLOBAL: PURBLEPLACE 0x01007f60
wchar_t tipWrongLockedFeatureNose[] = L"WrongLockedFeatureNose";

// GLOBAL: PURBLEPLACE 0x01007f30
wchar_t tipWrongLockedFeatureMouth[] = L"WrongLockedFeatureMouth";

// GLOBAL: PURBLEPLACE 0x01007e18
wchar_t tipRedXFeatureHair[] = L"RedXFeatureHair";

// GLOBAL: PURBLEPLACE 0x01007dec
wchar_t tipRedXFeatureAccessory[] = L"RedXFeatureAccessory";

// GLOBAL: PURBLEPLACE 0x01007dcc
wchar_t tipRedXFeatureEyes[] = L"RedXFeatureEyes";

// GLOBAL: PURBLEPLACE 0x01007dac
wchar_t tipRedXFeatureNose[] = L"RedXFeatureNose";

// GLOBAL: PURBLEPLACE 0x01007d88
wchar_t tipRedXFeatureMouth[] = L"RedXFeatureMouth";

// GLOBAL: PURBLEPLACE 0x01007d58
wchar_t tipGreenCheckedFeatureHair[] = L"GreenCheckedFeatureHair";

// GLOBAL: PURBLEPLACE 0x01007d1c
wchar_t tipGreenCheckedFeatureAccessory[] = L"GreenCheckedFeatureAccessory";

// GLOBAL: PURBLEPLACE 0x01007cec
wchar_t tipGreenCheckedFeatureEyes[] = L"GreenCheckedFeatureEyes";

// GLOBAL: PURBLEPLACE 0x01007cbc
wchar_t tipGreenCheckedFeatureNose[] = L"GreenCheckedFeatureNose";

// GLOBAL: PURBLEPLACE 0x01007c88
wchar_t tipGreenCheckedFeatureMouth[] = L"GreenCheckedFeatureMouth";

// FUNCTION: PURBLEPLACE 0x0103bb7b
void BAPTipManager::OnSetFaceFeature(FaceFeatureButton* button)
{
    hasSetFeature = true;
    if (!g_pPurblePlaceManager->settings->showTips)
        return;

    NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
    int x = static_cast<int>(node->width) / -3;
    unsigned int type = button->feature->featureType;
    if (button->GetCheckBoxState() == 3)
    {
        if (type == FaceFeature::Hair)
            ShowSimpleTip(node, tipRedXFeatureHair, x, 0, false, false, 0);
        else if (type == FaceFeature::Accessory)
            ShowSimpleTip(node, tipRedXFeatureAccessory, x, 0, false, false, 0);
        else if (type == FaceFeature::Eyes)
            ShowSimpleTip(node, tipRedXFeatureEyes, x, 0, false, false, 0);
        else if (type == FaceFeature::Nose)
            ShowSimpleTip(node, tipRedXFeatureNose, x, 0, false, false, 0);
        else if (type == FaceFeature::Mouth)
            ShowSimpleTip(node, tipRedXFeatureMouth, x, 0, false, false, 0);
    }
    else if (g_pBuildAPurbleGame->featureSet->GetFirstMarkedOK(type) && button->GetCheckBoxState() != 2)
    {
        if (type == FaceFeature::Hair)
            ShowSimpleTip(node, tipGreenCheckedFeatureHair, x, 0, false, false, 0);
        else if (type == FaceFeature::Accessory)
            ShowSimpleTip(node, tipGreenCheckedFeatureAccessory, x, 0, false, false, 0);
        else if (type == FaceFeature::Eyes)
            ShowSimpleTip(node, tipGreenCheckedFeatureEyes, x, 0, false, false, 0);
        else if (type == FaceFeature::Nose)
            ShowSimpleTip(node, tipGreenCheckedFeatureNose, x, 0, false, false, 0);
        else if (type == FaceFeature::Mouth)
            ShowSimpleTip(node, tipGreenCheckedFeatureMouth, x, 0, false, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0103bcc2
void BAPTipManager::OnRightLockedFeatureClicked(FaceFeature* feature)
{
    if (!g_pPurblePlaceManager->settings->showTips)
        return;

    NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
    int x = static_cast<int>(node->width) / -3;
    int type = feature->featureType;
    if (type == FaceFeature::Hair)
        ShowSimpleTip(node, tipRightLockedFeatureHair, x, 0, false, false, 0);
    else if (type == FaceFeature::Accessory)
        ShowSimpleTip(node, tipRightLockedFeatureAccessory, x, 0, false, false, 0);
    else if (type == FaceFeature::Eyes)
        ShowSimpleTip(node, tipRightLockedFeatureEyes, x, 0, false, false, 0);
    else if (type == FaceFeature::Nose)
        ShowSimpleTip(node, tipRightLockedFeatureNose, x, 0, false, false, 0);
    else if (type == FaceFeature::Mouth)
        ShowSimpleTip(node, tipRightLockedFeatureMouth, x, 0, false, false, 0);
}

// FUNCTION: PURBLEPLACE 0x0103bd52
void BAPTipManager::OnWrongLockedFeatureClicked(FaceFeature* feature)
{
    if (!g_pPurblePlaceManager->settings->showTips)
        return;

    NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
    int x = static_cast<int>(node->width) / -3;
    int type = feature->featureType;
    if (type == FaceFeature::Hair)
        ShowSimpleTip(node, tipWrongLockedFeatureHair, x, 0, false, false, 0);
    else if (type == FaceFeature::Accessory)
        ShowSimpleTip(node, tipWrongLockedFeatureAccessory, x, 0, false, false, 0);
    else if (type == FaceFeature::Eyes)
        ShowSimpleTip(node, tipWrongLockedFeatureEyes, x, 0, false, false, 0);
    else if (type == FaceFeature::Nose)
        ShowSimpleTip(node, tipWrongLockedFeatureNose, x, 0, false, false, 0);
    else if (type == FaceFeature::Mouth)
        ShowSimpleTip(node, tipWrongLockedFeatureMouth, x, 0, false, false, 0);
}

// FUNCTION: PURBLEPLACE 0x0103bde2
bool BAPTipManager::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"TipManager");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::ToXml", L"Unable to create root tip manager node");
        return false;
    }
    XmlNode* disabled = SerializableData::AppendEmptyNode(root, L"DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::ToXml", L"Unable to create root disabled tips node");
        return false;
    }
    Array<Str*> disabledTips;
    tipManager->GetDisabledTips(disabledTips);
    unsigned int count = disabledTips.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!SerializableData::AppendWsz(disabled, L"TipID", disabledTips.data[i]->text))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::ToXml", L"Unable to create tip id node");
            return false;
        }
        delete disabledTips.data[i];
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103bec5
void BAPTipManager::QueueTip(NodeBase* pv, const wchar_t* Source, int x, int y, bool disableAfterShow,
                             bool disableRollover, NodeSprite* sprite, const wchar_t* text,
                             void(__stdcall* callback)(QueuedTip*), void* data)
{
    int posX = 0;
    int posY = 0;
    pv->GetLayoutLocation(&posX, &posY);
    posX += x;
    posY += y;
    QueuedTip* tip = new QueuedTip();
    tip->x = posX;
    tip->y = posY;
    tip->disableAfterShow = disableAfterShow;
    tip->disableRollover = disableRollover;
    tip->name = Source;
    tip->sprite = sprite;
    tip->text = text;
    tip->callback = callback;
    tip->data = data;
    tips.Add(tip);
}

// FUNCTION: PURBLEPLACE 0x0103bf61
void BAPTipManager::Update()
{
    NodeSprite* sprite = 0;
    if (tips.count)
    {
        if (!tipManager->tipActive)
        {
            QueuedTip* tip = tips.data[0];
            wchar_t* name = tip->name.text;
            if (tipManager->IsTipEnabled(name) == true)
            {
                NodeSprite* spriteOriginal = tip->sprite;
                if (spriteOriginal)
                {
                    sprite = spriteOriginal->Copy();
                    sprite->SetVisible(true);
                    sprite->SetAlpha(255);
                    if (sprite)
                    {
                        const wchar_t* text = tip->text;
                        if (text)
                            NodeBase::Create(text, sprite);
                    }
                }
                tipManager->ShowTipIfEnabledAtLoc(name, tip->disableAfterShow, tip->x, tip->y, sprite, true);
                if (tip->disableRollover)
                    tipManager->SetRolloverDisabled();
                if (tip->callback)
                    tip->callback(tip);
            }
            delete tip;
            tips.Remove(0);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103c01e
void BAPTipManager::ClearTipQueue()
{
    for (unsigned int i = 0; i < tips.count; ++i)
        delete tips.data[i];
    tips.RemoveAll();
    tips.FreeExtra();
}
// FUNCTION: PURBLEPLACE 0x0103c051
void BAPTipManager::OnNewGameCreated(bool reset)
{
    (void)reset;
    hasSetFeature = false;
    hintCycleIndex = 0;
    ClearTipQueue();
    wchar_t* name = const_cast<wchar_t*>(&g_BAPHintNames[0][0]);
    int count = 65;
    do
    {
        tipManager->ToggleTipEnabled(name, true);
        name += 32;
        --count;
    } while (count);
    g_pBuildAPurbleGame->gameSettings->numHints = 0;
    for (int i = 0; i < 5; ++i)
    {
        featureFlags[0][i] = false;
        featureFlags[1][i] = false;
    }
}
// FUNCTION: PURBLEPLACE 0x0103c0a9
void BAPTipManager::ShowBeginnerModeHint(bool show)
{
    wchar_t destination[128];
    memset(destination, 0, sizeof(destination));
    wchar_t colorNames[5][16] = {L"Red", L"Purple", L"Yellow", L"Blue", L"Green"};
    wchar_t genericNames[3][16] = {L"Generic1", L"Generic2", L"Generic3"};
    wchar_t featureNames[5][16] = {L"Hair", L"Eyes", L"Nose", L"Mouth", L"Accessory"};
    Curtain* curtain = g_pBuildAPurbleGame->curtain;
    NodeBase* parent = curtain->rootNode;
    int x = parent->width / -3;
    Face* winFace = g_pBuildAPurbleGame->winFace;
    bool queued = false;
    for (unsigned int i = 0; i < 5; ++i)
    {
        int color = winFace->GetFeatureColor(i);
        if (featureFlags[1][i] && color >= 0)
        {
            featureFlags[1][i] = false;
            wcsncpy_s(destination, 0x80u, L"PosHint", 7u);
            wcsncat_s(destination, 0x80u, featureNames[i], 0x10u);
            const wchar_t* suffix;
            if (rand() % 2 == 0)
                suffix = colorNames[color];
            else
                suffix = genericNames[rand() % 3];
            wcsncat_s(destination, 0x80u, suffix, 0x10u);
            if (tipManager->IsTipEnabled(destination))
            {
                NodeSprite* icon = winFace->GetFeatureIcon(i);
                if (queued)
                {
                    QueueTip(parent, destination, x, 0, true, show, icon, L"UI/BuildAPurble/GreenCheck_Large.xml", 0,
                             0);
                }
                else
                {
                    NodeSprite* copy = 0;
                    if (icon)
                    {
                        copy = icon->Copy();
                        NodeBase::Create(L"UI/BuildAPurble/GreenCheck_Large.xml", static_cast<NodeBase*>(copy));
                    }
                    ShowSimpleTip(parent, destination, x, 0, true, show, copy);
                    ClearTipQueue();
                }
                queued = true;
            }
        }
    }
    if (!queued)
    {
        Array<int> wrong(16);
        for (unsigned int i = 0; i < 5; ++i)
        {
            if (!featureFlags[0][i] && winFace->GetFeatureColor(i) >= 0)
                wrong.Add(static_cast<int>(i));
        }
        if (wrong.count)
        {
            if (hintCycleIndex >= static_cast<int>(wrong.count))
                hintCycleIndex = 0;
            int feature = wrong.data[hintCycleIndex++];
            wcsncpy_s(destination, 0x80u, L"NegHint", 7u);
            wcsncat_s(destination, 0x80u, featureNames[feature], 0x10u);
            NodeSprite* icon = winFace->GetFeatureIcon(static_cast<unsigned int>(feature));
            NodeSprite* copy = 0;
            if (icon)
                copy = icon->Copy();
            if (copy)
                NodeBase::Create(L"UI/BuildAPurble/RedX_Large.xml", static_cast<NodeBase*>(copy));
            int color = winFace->GetFeatureColor(static_cast<unsigned int>(feature));
            if (color >= 0)
            {
                const wchar_t* suffix;
                if (rand() % 2 == 0)
                    suffix = colorNames[color];
                else
                    suffix = genericNames[rand() % 3];
                wcsncat_s(destination, 0x80u, suffix, 0x10u);
                ShowSimpleTip(parent, destination, x, 0, false, show, copy);
            }
        }
        else
        {
            Log(0x40001u, L"BuildAPurbleGame::ShowIntermediateModeHint() - There should be at lease one wrong feature");
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103c59a
void BAPTipManager::QueueGreenCheckTip(int feature, int color, bool disableRollover)
{
    if ((g_pPurblePlaceManager->settings->showTips || disableRollover) && tipManager->IsTipEnabled(L"GreenCheckTip"))
    {
        FaceFeatureButton* button = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, color);
        if (button)
        {
            if (button->GetCheckBoxState() != 2)
            {
                NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
                QueueTip(node, L"GreenCheckTip", 0, -25, true, disableRollover, 0, 0, OnFaceFeatureCheckBoxTip,
                         button->checkBox);
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103c61e
void BAPTipManager::QueueRedXTip(int feature, int color, bool disableRollover)
{
    if ((g_pPurblePlaceManager->settings->showTips || disableRollover) && tipManager->IsTipEnabled(L"RedXTip"))
    {
        FaceFeatureButton* button = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, color);
        if (button)
        {
            if (button->GetCheckBoxState() != 3)
            {
                NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
                QueueTip(node, L"RedXTip", 0, -25, true, disableRollover, 0, 0, OnFaceFeatureCheckBoxTip,
                         button->checkBox);
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103c6a2
void BAPTipManager::QueueColorCountTip()
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        if (g_pBuildAPurbleGame->GetGameDifficulty() == 2)
        {
            NodeBase* node = g_pBuildAPurbleGame->curtain->rootNode;
            QueueTip(node, L"ColorCountTipADV", node->width / -3, -25, true, false, 0, 0, 0, 0);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103c6f5
void BAPTipManager::Cleanup()
{
    delete tipManager;
    tipManager = 0;
    if (overlayNode)
    {
        overlayNode->DeleteSelf();
        overlayNode = 0;
    }
    ClearTipQueue();
}

// FUNCTION: PURBLEPLACE 0x0103c724
void BAPTipManager::ShowIntermediateModeHint(bool show)
{
    wchar_t destination[128];
    memset(destination, 0, sizeof(destination));
    wchar_t colorNames[5][16] = {L"Red", L"Purple", L"Yellow", L"Blue", L"Green"};
    wchar_t genericNames[3][16] = {L"Generic1", L"Generic2", L"Generic3"};
    wchar_t featureNames[5][16] = {L"Hair", L"Eyes", L"Nose", L"Mouth", L"Accessory"};
    Curtain* curtain = g_pBuildAPurbleGame->curtain;
    NodeBase* parent = curtain->rootNode;
    int x = parent->width / -3;
    Face* winFace = g_pBuildAPurbleGame->winFace;
    Face* guessFace = g_pBuildAPurbleGame->face;
    bool queued = false;
    for (unsigned int i = 0; i < 5; ++i)
    {
        int color = winFace->GetFeatureColor(i);
        if (featureFlags[1][i] && color >= 0)
        {
            featureFlags[1][i] = false;
            wcsncpy_s(destination, 0x80u, L"PosHint", 7u);
            wcsncat_s(destination, 0x80u, featureNames[i], 0x10u);
            const wchar_t* suffix;
            if (rand() % 2 == 0)
                suffix = colorNames[color];
            else
                suffix = genericNames[rand() % 3];
            wcsncat_s(destination, 0x80u, suffix, 0x10u);
            if (tipManager->IsTipEnabled(destination))
            {
                NodeSprite* icon = winFace->GetFeatureIcon(i);
                if (queued)
                {
                    QueueTip(parent, destination, x, 0, true, show, icon, L"UI/BuildAPurble/GreenCheck_Large.xml", 0,
                             0);
                }
                else
                {
                    NodeSprite* copy = 0;
                    if (icon)
                    {
                        copy = icon->Copy();
                        NodeBase::Create(L"UI/BuildAPurble/GreenCheck_Large.xml", static_cast<NodeBase*>(copy));
                    }
                    ShowSimpleTip(parent, destination, x, 0, true, show, copy);
                    ClearTipQueue();
                }
                QueueGreenCheckTip(i, static_cast<unsigned int>(color), show);
                queued = true;
            }
        }
    }
    if (!queued)
    {
        Array<int> wrong(16);
        for (unsigned int i = 0; i < 5; ++i)
        {
            int color = winFace->GetFeatureColor(i);
            if (!featureFlags[0][i] && color >= 0)
            {
                bool foundPair = false;
                for (unsigned int j = 0; j < 5; ++j)
                {
                    if (j == i)
                        continue;
                    int otherColor = guessFace->GetFeatureColor(j);
                    if (!featureFlags[0][j] && otherColor >= 0 && color == otherColor)
                    {
                        wcsncpy_s(destination, 0x80u, L"RCWFHint", 8u);
                        wcsncat_s(destination, 0x80u, featureNames[i], 0x10u);
                        wcsncat_s(destination, 0x80u, colorNames[color], 0x10u);
                        if (tipManager->IsTipEnabled(destination))
                        {
                            foundPair = true;
                            break;
                        }
                    }
                }
                if (foundPair)
                {
                    NodeSprite* icon = winFace->GetFeatureIcon(i);
                    NodeSprite* copy = 0;
                    if (icon)
                    {
                        copy = icon->Copy();
                        NodeBase::Create(L"UI/BuildAPurble/RedX_Large.xml", static_cast<NodeBase*>(copy));
                    }
                    ShowSimpleTip(parent, destination, x, 0, true, show, copy);
                    QueueRedXTip(i, static_cast<unsigned int>(color), show);
                    return;
                }
                wrong.Add(static_cast<int>(i));
            }
        }
        if (wrong.count)
        {
            if (hintCycleIndex >= static_cast<int>(wrong.count))
                hintCycleIndex = 0;
            int feature = wrong.data[hintCycleIndex++];
            int color = winFace->GetFeatureColor(static_cast<unsigned int>(feature));
            if (color >= 0)
            {
                wcsncpy_s(destination, 0x80u, L"NegHint", 7u);
                wcsncat_s(destination, 0x80u, featureNames[feature], 0x10u);
                NodeSprite* icon = winFace->GetFeatureIcon(static_cast<unsigned int>(feature));
                NodeSprite* copy = 0;
                if (icon)
                {
                    copy = icon->Copy();
                    NodeBase::Create(L"UI/BuildAPurble/RedX_Large.xml", static_cast<NodeBase*>(copy));
                }
                const wchar_t* suffix;
                if (rand() % 2 == 0)
                    suffix = colorNames[color];
                else
                    suffix = genericNames[rand() % 3];
                wcsncat_s(destination, 0x80u, suffix, 0x10u);
                ShowSimpleTip(parent, destination, x, 0, false, show, copy);
                QueueRedXTip(static_cast<unsigned int>(feature), static_cast<unsigned int>(color), show);
            }
        }
        else
        {
            Log(0x40001u, L"BuildAPurbleGame::ShowIntermediateModeHint() - There should be at lease one wrong feature");
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0103cd8a
void BAPTipManager::ShowAdvancedModeHint()
{
    wchar_t colorNames[5][16] = {L"Red", L"Purple", L"Yellow", L"Blue", L"Green"};
    wchar_t genericNames[3][16] = {L"Generic1", L"Generic2", L"Generic3"};
    wchar_t featureNames[5][16] = {L"Hair", L"Eyes", L"Nose", L"Mouth", L"Accessory"};
    int feature = -1;
    BAPRoundData* round = g_pBuildAPurbleGame->gameSettings;
    BAPConstants* constants = g_pBuildAPurbleGame->constants;
    if (round->guesses > constants->negHintGuessLimit)
    {
        for (unsigned int i = 0; i < 5; ++i)
        {
            if (featureFlags[1][i] == true)
            {
                featureFlags[1][i] = false;
                feature = static_cast<int>(i);
                break;
            }
        }
    }
    wchar_t destination[128];
    memset(destination, 0, sizeof(destination));
    Face* winFace = g_pBuildAPurbleGame->winFace;
    NodeSprite* copy = 0;
    if (feature >= 0)
    {
        wcsncat_s(destination, 0x80u, L"PosHint", 7u);
        wcsncat_s(destination, 0x80u, featureNames[feature], 0x10u);
        unsigned int color = static_cast<unsigned int>(winFace->GetFeatureColor(static_cast<unsigned int>(feature)));
        if (static_cast<int>(color) < 0)
            return;
        NodeSprite* icon = winFace->GetFeatureIcon(static_cast<unsigned int>(feature));
        if (icon)
        {
            copy = icon->Copy();
            NodeBase::Create(L"UI/BuildAPurble/GreenCheck_Large.xml", static_cast<NodeBase*>(copy));
        }
        const wchar_t* suffix;
        if (rand() % 2 == 0)
            suffix = colorNames[color];
        else
            suffix = genericNames[rand() % 3];
        wcsncat_s(destination, 0x80u, suffix, 0x10u);
        QueueGreenCheckTip(static_cast<unsigned int>(feature), color, true);
    }
    else
    {
        wcsncat_s(destination, 0x80u, L"NegHint", 7u);
        Array<int> wrong(16);
        for (unsigned int i = 0; i < 5; ++i)
        {
            if (!featureFlags[0][i] && winFace->GetFeatureColor(i) >= 0)
                wrong.Add(static_cast<int>(i));
        }
        if (!wrong.count)
        {
            Log(0x40001u, L"BuildAPurbleGame::ShowHint() - There should be at lease one wrong feature");
            return;
        }
        if (hintCycleIndex >= static_cast<int>(wrong.count))
            hintCycleIndex = 0;
        int selected = wrong.data[hintCycleIndex++];
        int color = winFace->GetFeatureColor(static_cast<unsigned int>(selected));
        if (color < 0)
            return;
        wcsncat_s(destination, 0x80u, featureNames[selected], 0x10u);
        NodeSprite* icon = winFace->GetFeatureIcon(static_cast<unsigned int>(selected));
        if (icon)
        {
            copy = icon->Copy();
            NodeBase::Create(L"UI/BuildAPurble/RedX_Large.xml", static_cast<NodeBase*>(copy));
        }
        const wchar_t* suffix;
        if (rand() % 2 == 0)
            suffix = colorNames[color];
        else
            suffix = genericNames[rand() % 3];
        wcsncat_s(destination, 0x80u, suffix, 0x10u);
        QueueRedXTip(static_cast<unsigned int>(selected), static_cast<unsigned int>(color), true);
    }
    Curtain* curtain = g_pBuildAPurbleGame->curtain;
    NodeBase* parent = curtain->rootNode;
    ShowSimpleTip(parent, destination, parent->width / -3, 0, false, true, copy);
}

// FUNCTION: PURBLEPLACE 0x0103d1fb
BAPTipManager::~BAPTipManager()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0103d24a
bool BAPTipManager::Init(const wchar_t* fileName, NodeBase* parent)
{
    if (!fileName)
        return false;
    const XmlNode* xml = g_pXmlManager->GetXml(fileName);
    if (!xml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::Init", L"Unable to load the tip xml.");
        Cleanup();
        return false;
    }
    overlayNode = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!overlayNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::Init", L"Failed to create tip container");
        Cleanup();
        return false;
    }
    overlayNode->SetSize(0, overlayNode->height);
    overlayNode->SetSize(overlayNode->width, 0);
    overlayNode->interactive = false;
    tipManager = new TipManager(xml, overlayNode, false);
    if (!tipManager)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::Init", L"Failed to create tip manager instance");
        Cleanup();
        return false;
    }
    tipManager->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    return true;
}

// FUNCTION: PURBLEPLACE 0x0103d32d
void BAPTipManager::ShowHint(bool show)
{
    if (g_pPurblePlaceManager->settings->showTips || show)
    {
        BAPRoundData* round = g_pBuildAPurbleGame->gameSettings;
        if (!round->guesses)
        {
            ShowNoGuessesMadeTip(show);
            return;
        }
        if (hasSetFeature == true)
        {
            Curtain* curtain = g_pBuildAPurbleGame->curtain;
            NodeBase* parent = curtain->rootNode;
            ShowSimpleTip(parent, L"NoHintForNewFace", parent->width / -3, 0, show, false, 0);
        }
        else
        {
            if (show == true)
                ++round->numHints;
            unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
            switch (difficulty)
            {
            case 0:
                ShowBeginnerModeHint(show);
                break;
            case 1:
                ShowIntermediateModeHint(show);
                break;
            case 2:
                if (show == true)
                    ShowAdvancedModeHint();
                break;
            default:
                Log(0x40001u, L"BAPTipManager::ShowHint() - No hint available for unknown difficulty mode=%u",
                    difficulty);
                break;
            }
        }
    }
}
// FUNCTION: PURBLEPLACE 0x0103d3fa
void BAPTipManager::OnGuessMade(bool* const previousFeatures, bool* const currentFeatures)
{
    hasSetFeature = false;
    hintCycleIndex = 0;
    for (unsigned int i = 0; i < 5; ++i)
    {
        featureFlags[0][i] = currentFeatures[i];
        Face* winFace = g_pBuildAPurbleGame->winFace;
        if (winFace->GetFeatureColor(i) >= 0)
        {
            if (!previousFeatures[i] && currentFeatures[i])
            {
                featureFlags[1][i] = true;
            }
            else if (featureFlags[1][i] && !currentFeatures[i])
            {
                featureFlags[1][i] = false;
            }
        }
    }
    if (g_pPurblePlaceManager->settings->showTips)
    {
        BAPRoundData* round = g_pBuildAPurbleGame->gameSettings;
        if (!round->guesses)
        {
            Curtain* curtain = g_pBuildAPurbleGame->curtain;
            NodeBase* parent = curtain->rootNode;
            ShowSimpleTip(parent, tipNoGuessesMade, parent->width / -3, 0, false, false, 0);
        }
        else if (hasSetFeature == true)
        {
            Curtain* curtain = g_pBuildAPurbleGame->curtain;
            NodeBase* parent = curtain->rootNode;
            ShowSimpleTip(parent, L"NoHintForNewFace", parent->width / -3, 0, false, false, 0);
        }
        else
        {
            unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
            switch (difficulty)
            {
            case 0:
                ShowBeginnerModeHint(false);
                break;
            case 1:
                ShowIntermediateModeHint(false);
                break;
            case 2:
                break;
            default:
                Log(0x40001u, L"BAPTipManager::ShowHint() - No hint available for unknown difficulty mode=%u",
                    difficulty);
                break;
            }
        }
    }
    QueueColorCountTip();
}

// FUNCTION: PURBLEPLACE 0x01042419
__declspec(noinline) CCTipManager::QueuedTip::QueuedTip()
{
    x = y = 0;
    disableAfterShow = false;
    callback = 0;
    data = 0;
}

// FUNCTION: PURBLEPLACE 0x0104243a
void CCTipManager::MoveToFront()
{
    if (overlayNode)
        overlayNode->MoveToFront();
}

// FUNCTION: PURBLEPLACE 0x01042447
void CCTipManager::HideTip()
{
    tipManager->HideTip(false);
}

// FUNCTION: PURBLEPLACE 0x01042452
void CCTipManager::DestroyLastTip()
{
    tipManager->DestroyLastTip();
}

// FUNCTION: PURBLEPLACE 0x0104245a
bool CCTipManager::GetIsTipActive()
{
    return tipManager->tipActive != 0;
}

// GLOBAL: PURBLEPLACE 0x0102545c
unsigned int g_startHereToolIndex = 0;

// FUNCTION: PURBLEPLACE 0x01042468
void CCTipManager::ChooseStartGameTip()
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        ComfyCakesGeneralData* settings = g_pComfyCakesGame->generalData;
        bool single = settings->singleCake == true || settings->difficulty == 0;
        g_pComfyCakesGame->gameStartTipPending = false;
        if (single == true)
        {
            if (tipManager->IsTipEnabled(L"GameStartFirstA"))
                g_pComfyCakesGame->chef->Show(4, false, L"GameStartFirstA", false, -1);
            else
                g_pComfyCakesGame->chef->Show(4, false, L"GameStartNextA", false, -1);
        }
        else
        {
            if (tipManager->IsTipEnabled(L"GameStartFirstB"))
                g_pComfyCakesGame->chef->Show(4, false, L"GameStartFirstB", false, -1);
            else
                g_pComfyCakesGame->chef->Show(4, false, L"GameStartNextB", false, -1);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010424f1
bool CCTipManager::FromXml(const XmlNode* node)
{
    const XmlNode* disabled = node->XPathElementSearchSingle(L"/TipManager/DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::FromXml", L"Missing the disabled tips node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** list = disabled->XPathElementSearch(L"/TipID", &count);
    unsigned int i = 0;
    wchar_t* value = 0;
    while (i < count)
    {
        value = list[i]->GetNodeValue();
        if (value)
            tipManager->ToggleTipEnabled(value, false);
        delete[] value;
        ++i;
    }
    delete[] list;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01042583
CCTipManager::CCTipManager()
{
    idleSeconds = g_tipDelay;
    chefAnchor = 0;
    tipManager = 0;
    overlayNode = 0;
    timerEvent = 0;
    tipStage = 0;
    idleTipShown = showInitialIdleTip = false;
}

// FUNCTION: PURBLEPLACE 0x010425ca
void __stdcall CCTipManager::OnStartHereTip(CCTipManager::QueuedTip* tip)
{
    (void)tip;
    g_pComfyCakesGame->tools.data[g_startHereToolIndex]->PlayHighlightAnimation();
}
// FUNCTION: PURBLEPLACE 0x010425e6
void CCTipManager::ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y, bool disableAfterShow)
{
    if (tipManager->tipActive)
    {
        Log(0x400000u, L"CCTipManager::ShowSimpleTip() - Tip named \"%s\" got stomped",
            tipManager->GetActiveTipName().text);
    }
    NodeBase* node = chefAnchor;
    int posX = 0;
    int posY = 0;
    node->GetLayoutLocation(&posX, &posY);
    tipManager->ShowTipIfEnabledAtLoc(name, disableAfterShow, posX, posY, 0, true);
}

// FUNCTION: PURBLEPLACE 0x01042663
void CCTipManager::QueueTip(NodeBase* node, const wchar_t* Source, int x, int y, bool disableAfterShow,
                            void(__stdcall* callback)(QueuedTip*), void* data)
{
    QueuedTip* tip = new QueuedTip;
    node->GetLayoutLocation(&tip->x, &tip->y);
    tip->x += x;
    tip->y += y;
    tip->disableAfterShow = disableAfterShow;
    tip->name = Source;
    tip->callback = callback;
    tip->data = data;
    tips.Add(tip);
}

// FUNCTION: PURBLEPLACE 0x010426ed
void CCTipManager::RemoveQueuedTip(const wchar_t* requested)
{
    for (unsigned int i = 0; i < tips.count;)
    {
        QueuedTip* tip = tips.data[i];
        const wchar_t* name = tip->name.text;
        if (wcsncmp(name, requested, wcslen(name)) == 0)
        {
            tips.Remove(i);
            delete tip;
        }
        else
        {
            ++i;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01042753
bool CCTipManager::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"TipManager");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::ToXml", L"Unable to create root tip manager node");
        return false;
    }
    XmlNode* disabled = SerializableData::AppendEmptyNode(root, L"DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::ToXml", L"Unable to create root disabled tips node");
        return false;
    }
    Array<Str*> disabledTips;
    tipManager->GetDisabledTips(disabledTips);
    for (unsigned int i = 0; i < disabledTips.count; ++i)
    {
        if (!SerializableData::AppendWsz(disabled, L"TipID", disabledTips.data[i]->text))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::ToXml", L"Unable to create tip id node");
            return false;
        }
        delete disabledTips.data[i];
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104283b
void CCTipManager::Update()
{
    if (!tips.count || tipManager->tipActive || g_pComfyCakesGame->chef->state)
        return;
    QueuedTip* tip = tips.data[0];
    if (tipManager->IsTipEnabled(tip->name.text))
    {
        tipManager->ShowTipIfEnabledAtLoc(tip->name.text, tip->disableAfterShow, tip->x, tip->y, 0, true);
        if (tip->callback)
            tip->callback(tip);
    }
    delete tip;
    tips.Remove(0);
}
// FUNCTION: PURBLEPLACE 0x010428b8
void CCTipManager::ClearTipQueue()
{
    for (unsigned int i = 0; i < tips.count; ++i)
        delete tips.data[i];
    tips.count = 0;
    tips.FreeExtra();
}

// FUNCTION: PURBLEPLACE 0x010428eb
void CCTipManager::OnNewGameCreated()
{
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    unsigned int ev = g_pPurblePlaceManager->CreateTimerEvent(static_cast<IEventListener*>(this), 1.0f);
    idleSeconds = 30.0f;
    timerEvent = ev;
    tipStage = 0;
    chefAnchor = g_pComfyCakesGame->chef->overlayNode;
    if (g_pPurblePlaceManager->settings->showTips == true)
    {
        ChooseStartGameTip();
        if (showInitialIdleTip == true)
            QueueTip(chefAnchor, L"GamePlayIdleStart", 0, 0, false, OnStartHereTip, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x01042971
void CCTipManager::OnExistingGameLoaded()
{
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    unsigned int ev = g_pPurblePlaceManager->CreateTimerEvent(static_cast<IEventListener*>(this), 1.0f);
    idleSeconds = 30.0f;
    timerEvent = ev;
    tipStage = g_pComfyCakesGame->GetHasGameStarted() == true ? 4 : 0;
    chefAnchor = g_pComfyCakesGame->chef->overlayNode;
    if (!g_pComfyCakesGame->settingsLoaded)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            ChooseStartGameTip();
            QueueTip(chefAnchor, L"GamePlayIdleStart", 0, 0, false, OnStartHereTip, 0);
        }
    }
}
// FUNCTION: PURBLEPLACE 0x01042a12
void CCTipManager::OnGameEnded()
{
    tipManager->HideTip(false);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    ClearTipQueue();
}

// FUNCTION: PURBLEPLACE 0x01042a40
void CCTipManager::OnIdleTimerFired()
{
    if (tipStage == 0)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            ShowSimpleTip(chefAnchor, L"GamePlayIdleStart", 0, 0, false);
            Tool* tool = g_pComfyCakesGame->tools.data[g_startHereToolIndex];
            tool->PlayHighlightAnimation();
            CakeScreen* screen = g_pComfyCakesGame->cakeScreen;
            screen->PlayHighlightAnimation();
        }
    }
    else if (tipStage == 1 && !idleTipShown)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            g_pComfyCakesGame->PlaySlideRightHighlightAnimation();
            ShowSimpleTip(chefAnchor, L"GamePlayCakePanIdle", 0, 0, false);
        }
        idleTipShown = true;
    }
}
// FUNCTION: PURBLEPLACE 0x01042ad4
void CCTipManager::OnChefTip(NodeBase* node, wchar_t* tip)
{
    if (g_pPurblePlaceManager->settings->showTips == true)
    {
        bool disableAfterShow = false;
        bool explicitTip = false;
        if (!wcscmp(tip, L"GameStartFirstA") || !wcscmp(tip, L"GameStartFirstB"))
        {
            disableAfterShow = true;
            explicitTip = true;
        }
        if (!wcscmp(tip, L"GameStartNextA") || !wcscmp(tip, L"GameStartNextB"))
        {
            if (g_pComfyCakesGame->startTipPending == true)
                ShowSimpleTip(node, tip, 0, 0, disableAfterShow);
            explicitTip = true;
        }
        else
        {
            ShowSimpleTip(node, tip, 0, 0, disableAfterShow);
        }
        if (explicitTip)
            g_pComfyCakesGame->startTipPending = false;
    }
}

// FUNCTION: PURBLEPLACE 0x01042c21
void CCTipManager::OnArrowButtonClick(NodeButton* button)
{
    idleSeconds = g_tipDelay;
    if (tipStage == 0)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            ShowSimpleTip(chefAnchor, L"GamePlayIdleStart", 0, 0, false);
            g_pComfyCakesGame->tools.data[g_startHereToolIndex]->PlayHighlightAnimation();
            g_pComfyCakesGame->cakeScreen->PlayHighlightAnimation();
        }
    }
    else if (tipStage == 1 && button == static_cast<NodeButton*>(g_pComfyCakesGame->rightButton))
    {
        tipStage = 2;
    }
}

// FUNCTION: PURBLEPLACE 0x01042ca2
void CCTipManager::OnToolButtonClick(NodeButton* button, int tool)
{
    (void)button;
    idleSeconds = g_tipDelay;
    bool lower = tool == 3 || tool == 4 || tool == 5;
    bool upper = tool == 0 || tool == 1 || tool == 2;
    if (tipStage == 0 && !lower)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            ShowSimpleTip(chefAnchor, L"GamePlayIdleStart", 0, 0, false);
            g_pComfyCakesGame->tools.data[g_startHereToolIndex]->PlayHighlightAnimation();
            CakeScreen* screen = g_pComfyCakesGame->cakeScreen;
            screen->PlayHighlightAnimation();
        }
    }
    else if (tipStage == 0 && lower == true)
    {
        tipStage = 1;
        RemoveQueuedTip(L"GamePlayIdleStart");
    }
    else if (tipStage == 1 && lower == true)
    {
        int offset = (g_pComfyCakesGame->stats->difficulty == 0) ? 3 : 2;
        Cake* targetCake = (g_pComfyCakesGame->cakeScreen)->GetCake();
        Cake* beltCake = (g_pComfyCakesGame->conveyor)->GetCake(offset);
        if (targetCake && beltCake)
        {
            Layer* layer = targetCake->GetLayer(0);
            Layer* beltLayer = beltCake->GetLayer(0);
            if (layer && beltLayer)
            {
                if (g_pPurblePlaceManager->settings->showTips == true && layer->shape == beltLayer->shape)
                {
                    g_pComfyCakesGame->PlaySlideRightHighlightAnimation();
                    ShowSimpleTip(chefAnchor, L"GamePlayDoubleCakePan", 0, 0, false);
                }
            }
            else
            {
                Log(0x400000u, L"CCTipManager::OnToolButtonClick() - TVLayer or Conveyor Layer is NULL!");
            }
        }
        else
        {
            Log(0x400000u, L"CCTipManager::OnToolButtonClick() - TVCake or Conveyor Cake is NULL!");
        }
    }
    else if (tipStage == 1 && !lower)
    {
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            g_pComfyCakesGame->PlaySlideRightHighlightAnimation();
            ShowSimpleTip(chefAnchor, L"GamePlayCakePanIdle", 0, 0, false);
        }
    }
    else if (tipStage == 2 && upper == true)
    {
        Cake* targetCake = g_pComfyCakesGame->cakeScreen->GetCake();
        Layer* targetLayer = targetCake->GetLayer(0);
        tipStage = (targetLayer->type != tool) + 3;
    }
    else if (tipStage == 3 && upper == true)
    {
        tipStage = 4;
        if (g_pPurblePlaceManager->settings->showTips == true)
        {
            g_pComfyCakesGame->PlaySlideRightHighlightAnimation();
            ShowSimpleTip(chefAnchor, L"GamePlayDoubleBatter", 0, 0, false);
        }
    }
    else if (tipStage == 3 && !upper)
    {
        tipStage = 4;
    }
}

__declspec(noinline) void CCTipManager::ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y,
                                                      bool disableAfterShow, NodeSprite* sprite)
{
    (void)parent;
    (void)name;
    (void)x;
    (void)y;
    (void)disableAfterShow;
    (void)sprite;
}

// FUNCTION: PURBLEPLACE 0x01042ed4
void CCTipManager::OnChefLeft()
{
    if (tipStage == 0)
        idleSeconds = g_tipDelay;
    if (showInitialIdleTip == true)
    {
        showInitialIdleTip = false;
        OnIdleTimerFired();
    }
}

// FUNCTION: PURBLEPLACE 0x01042ef3
void CCTipManager::HandleEvent(Event* event)
{
    if (event->type == Event::Timer)
    {
        float value = idleSeconds - 1.0f;
        idleSeconds = value;
        if (value <= 0.0f)
        {
            idleSeconds = g_tipDelay;
            OnIdleTimerFired();
        }
    }
}
// FUNCTION: PURBLEPLACE 0x01042f31
void CCTipManager::Cleanup()
{
    delete tipManager;
    tipManager = 0;
    if (overlayNode)
    {
        overlayNode->DeleteSelf();
        overlayNode = 0;
    }
    ClearTipQueue();
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x01042f78
CCTipManager::~CCTipManager()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01042fd7
bool CCTipManager::Init(const wchar_t* fileName, NodeBase* parent)
{
    if (!fileName)
        return false;
    const XmlNode* xml = g_pXmlManager->GetXml(fileName);
    if (!xml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::Init", L"Unable to load the tip xml.");
        Cleanup();
        return false;
    }
    NodeBase* container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    overlayNode = container;
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::Init", L"Failed to create tip container");
        Cleanup();
        return false;
    }
    container->SetSize(0, container->height);
    overlayNode->SetSize(overlayNode->width, 0);
    overlayNode->interactive = false;
    tipManager = new TipManager(xml, overlayNode, false);
    if (!tipManager)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CCTipManager::Init", L"Failed to create tip manager instance");
        Cleanup();
        return false;
    }
    tipManager->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105b28b
void TweakVars::Cleanup()
{
    for (unsigned int i = 0; i < vars.count; ++i)
        delete vars.values[i];
    vars.RemoveAll(true);
}

// FUNCTION: PURBLEPLACE 0x0105b2f5
TweakVars::TweakVars() : vars(0x10) {}

// FUNCTION: PURBLEPLACE 0x0105b305
TweakVars::~TweakVars()
{
    Cleanup();
}
// FUNCTION: PURBLEPLACE 0x0105b32d
bool TweakVars::Load(const wchar_t* fileName)
{
    if (!fileName)
    {
        Log(0x10001u, L"TweakVars::Load() - Null filename passed in.");
        return false;
    }
    g_pXmlManager->InvalidateXml(fileName);
    XmlNode* xml = g_pXmlManager->GetXml(fileName);
    if (!xml)
    {
        Log(0x10001u, L"TweakVars::Load() - Failed to load the tweak var xml.");
        return false;
    }
    wchar_t valueName[128];
    wchar_t valueText[128];
    memset(valueName, 0, sizeof(valueName));
    memset(valueText, 0, sizeof(valueText));
    unsigned int childCount = xml->GetChildCount();
    for (unsigned int i = 0; i < childCount; ++i)
    {
        const XmlNode* child = xml->GetChild(i);
        Binding* entry = 0;
        if (!child->GetNodeName(valueName, 128) || !vars.TryGet(valueName, &entry) ||
            !child->GetNodeValue(valueText, 128))
            continue;
        switch (entry->type)
        {
        case 0:
            *static_cast<int*>(entry->target) = wcstol(valueText, 0, 10);
            break;
        case 1:
            *static_cast<unsigned int*>(entry->target) = wcstoul(valueText, 0, 10);
            break;
        case 2:
            *static_cast<float*>(entry->target) = static_cast<float>(wcstod(valueText, 0));
            break;
        case 3:
            if (!_wcsicmp(valueText, L"true"))
                *static_cast<bool*>(entry->target) = true;
            else if (!_wcsicmp(valueText, L"false"))
                *static_cast<bool*>(entry->target) = false;
            break;
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105b58c
void TweakVars::Bind(const wchar_t* name, void* target, unsigned int type)
{
    Binding* entry = 0;
    if (!vars.TryGet(name, &entry))
    {
        entry = new Binding;
        vars.Add(name, entry);
    }
    entry->type = type;
    entry->target = target;
}

static void ReadTipText(const XmlNode* node, const wchar_t* path, Str& result)
{
    wchar_t* text = node->GetXmlStringAlloc(path);
    if (text)
    {
        result = text;
        delete[] text;
    }
}

static bool TipTextEquals(const XmlNode* node, const wchar_t* path, const wchar_t* expected)
{
    wchar_t* text = node->GetXmlStringAlloc(path);
    if (!text)
        return false;
    bool equal = wcscmp(text, expected) == 0;
    delete[] text;
    return equal;
}

// FUNCTION: PURBLEPLACE 0x0105b5cb
void TweakVars::BindUInt(const wchar_t* name, unsigned int* target)
{
    Bind(name, target, 1);
}

void TweakVars::BindInt(const wchar_t* name, int* target)
{
    Bind(name, target, 0);
}

// FUNCTION: PURBLEPLACE 0x0105b5e1
void TweakVars::BindFloat(const wchar_t* name, float* target)
{
    Bind(name, target, 2);
}

// FUNCTION: PURBLEPLACE 0x0105b5f7
void TweakVars::BindBool(const wchar_t* name, bool* target)
{
    Bind(name, target, 3);
}

// FUNCTION: PURBLEPLACE 0x01063ee3
void CONTipManager::FreeUI()
{
    tipManager->DestroyTip();
}

// FUNCTION: PURBLEPLACE 0x01063eeb
void CONTipManager::HideTip()
{
    tipManager->HideTip(false);
}

// FUNCTION: PURBLEPLACE 0x01063ef6
bool CONTipManager::FromXml(const XmlNode* node)
{
    const XmlNode* disabled = node->XPathElementSearchSingle(L"/TipManager/DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"BAPTipManager::FromXml", L"Missing the disabled tips node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** list = disabled->XPathElementSearch(L"/TipID", &count);
    unsigned int i = 0;
    wchar_t* value = 0;
    while (i < count)
    {
        value = list[i]->GetNodeValue();
        if (value)
            tipManager->ToggleTipEnabled(value, false);
        delete[] value;
        ++i;
    }
    delete[] list;
    tipManager->ToggleTipEnabled(L"GreenCheckTip", true);
    tipManager->ToggleTipEnabled(L"RedXTip", true);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01063fa5
__declspec(noinline) void CONTipManager::ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y,
                                                       bool disableAfterShow, bool disableRollover, NodeSprite* sprite)
{
    if (g_pPurblePlaceManager->settings->showTips)
    {
        if (sprite)
        {
            (static_cast<NodeBase*>(sprite))->SetVisible(true);
            sprite->SetAlpha(255);
        }
        int posX = 0;
        int posY = 0;
        parent->GetLayoutLocation(&posX, &posY);
        posX += x;
        posY += y;
        tipManager->ShowTipIfEnabledAtLoc(name, disableAfterShow, posX, posY, 0, true);
        if (disableRollover)
            tipManager->SetRolloverDisabled();
    }
}

// FUNCTION: PURBLEPLACE 0x0106402c
void CONTipManager::DestroyLastTip()
{
    tipManager->DestroyLastTip();
}

__declspec(noinline) void CONTipManager::ClearTipQueue() {}

// FUNCTION: PURBLEPLACE 0x01064034
CONTipManager::CONTipManager()
{
    tipManager = 0;
    overlayNode = 0;
}
// FUNCTION: PURBLEPLACE 0x01064079
void CONTipManager::ShowPurbleProfessorTip(wchar_t* name, int y, bool disableAfterShow)
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, name, 615, y, disableAfterShow, 0, 0);
}

// FUNCTION: PURBLEPLACE 0x010640a1
void CONTipManager::ShowTimeMeterTip()
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, L"TimeMeter", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x010640c1
void CONTipManager::ShowJokerFlipTip()
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, L"JokerFlip", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x010640e1
void CONTipManager::ShowChefFlipTip()
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, L"ChefFlip", 595, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x01064101
void CONTipManager::ShowSneakEmptyTip()
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, L"EmptySneak", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x01064121
void CONTipManager::ShowJarTip()
{
    NodeBase* parent = g_pConcentrationGame->gameRoot;
    ConRoundData* round = g_pConcentrationGame->round;
    unsigned int level = round->GetLevel();
    static const wchar_t* const jarTips[] = {L"Jar1", L"Jar2", L"Jar3", L"Jar4"};
    if (level < sizeof(jarTips) / sizeof(jarTips[0]))
        ShowSimpleTip(parent, jarTips[level], 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x01064175
void CONTipManager::ShowMixerFlipTip()
{
    NodeBase* parent = g_pConcentrationGame->gameRoot;
    if (g_pConcentrationGame->GetHasGameStarted())
        ShowSimpleTip(parent, L"MixerFlip", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x010641aa
void CONTipManager::ShowSneakFlipTip()
{
    NodeBase* parent = g_pConcentrationGame->gameRoot;
    if (g_pConcentrationGame->GetHasGameStarted())
        ShowSimpleTip(parent, L"SneakFlip", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x010641df
void CONTipManager::ShowClockFlipTip()
{
    ConRoundData* round = g_pConcentrationGame->round;
    if (round->IsTimed())
    {
        NodeBase* parent = g_pConcentrationGame->gameRoot;
        if (g_pConcentrationGame->GetHasGameStarted())
            ShowSimpleTip(parent, L"ClockFlip", 615, 125, true, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x01064220
void CONTipManager::ShowSneakTip()
{
    ShowSimpleTip(g_pConcentrationGame->gameRoot, L"SneakPeak", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x01064240
void CONTipManager::ShowBlankTip()
{
    NodeBase* parent = g_pConcentrationGame->gameRoot;
    if (g_pConcentrationGame->GetHasGameStarted())
        ShowSimpleTip(parent, L"BlankCard", 615, 125, true, false, 0);
}

// FUNCTION: PURBLEPLACE 0x01064275
bool CONTipManager::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"TipManager");
    if (!root)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::ToXml", L"Unable to create root tip manager node");
        return false;
    }
    XmlNode* disabled = SerializableData::AppendEmptyNode(root, L"DisabledTips");
    if (!disabled)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::ToXml", L"Unable to create root disabled tips node");
        return false;
    }
    Array<Str*> disabledTips;
    tipManager->GetDisabledTips(disabledTips);
    for (unsigned int i = 0; i < disabledTips.count; ++i)
    {
        if (!SerializableData::AppendWsz(disabled, L"TipID", disabledTips.data[i]->text))
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::ToXml", L"Unable to create tip id node");
            return false;
        }
        delete disabledTips.data[i];
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01064358
void CONTipManager::Cleanup()
{
    delete tipManager;
    tipManager = 0;
    ClearTipQueue();
}

D3DXTex::TF_Row::TF_Row()
{
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
}

// FUNCTION: PURBLEPLACE 0x01064377
CONTipManager::~CONTipManager()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x010643c6
bool CONTipManager::Init(const wchar_t* fileName, NodeBase* parent)
{
    if (!fileName)
        return false;
    const XmlNode* xml = g_pXmlManager->GetXml(fileName);
    if (!xml)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::Init", L"Unable to load the tip xml.");
        Cleanup();
        return false;
    }
    overlayNode = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!overlayNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::Init", L"Failed to create tip container");
        Cleanup();
        return false;
    }
    overlayNode->SetSize(0, overlayNode->height);
    overlayNode->SetSize(overlayNode->width, 0);
    overlayNode->interactive = false;
    tipManager = new TipManager(xml, overlayNode, false);
    if (!tipManager)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"CONTipManager::Init", L"Failed to create tip manager instance");
        Cleanup();
        return false;
    }
    tipManager->playAnimations = g_pPurblePlaceManager->settings->GetPlayAnimations();
    return true;
}
