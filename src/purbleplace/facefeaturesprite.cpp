#include <new>
#include "stringconstants.h"
#include "widgets.h"
#include "../runtime/oberlib/logging.h"
#include "nodebase.h"
#include "engine.h"
#include "xmlnode.h"
#include "audio.h"
#include "comfycakes.h"
#include "board.h"
#include "handlers.h"
#include "buildapurble.h"
#include "tips.h"
#include "concentration.h"
#include "concentrationui.h"
#include "card.h"
#include "conrounddata.h"
#include <wchar.h>
#include <stdlib.h>

#pragma intrinsic(wcslen)

// FUNCTION: PURBLEPLACE 0x0105066c
void FramedAnimation::Cleanup()
{
    if (node)
    {
        node->DeleteSelf();
        node = 0;
    }
    owner = 0;
    animation1 = 0;
    soundId = 0;
    animation2 = 0;
    counter = 0;
}

// FUNCTION: PURBLEPLACE 0x01050695
void FramedAnimation::Show()
{
    counter = 0;
    if (soundId)
        GameAudio::PlaySoundProto(soundId, false, 0);
    node->SetVisible(true);
    node->SetAnimation(0, true, true);
    if (animation1)
    {
        node->SetAnimationTime(animation1, 0.0f);
        node->ResumeAnimation(animation1);
        ++counter;
    }
    if (animation2)
    {
        node->SetAnimationTime(animation2, 0.0f);
        node->ResumeAnimation(animation2);
        ++counter;
    }
}

// FUNCTION: PURBLEPLACE 0x01050711
void FramedAnimation::Hide()
{
    counter = 0;
    if (soundId)
        GameAudio::StopSound(soundId, 0);
    node->SetAnimation(0, true, true);
    if (animation1)
        node->StopAnimation(animation1);
    if (animation2)
        node->StopAnimation(animation2);
    node->SetVisible(false);
}

// FUNCTION: PURBLEPLACE 0x01050763
void FramedAnimation::CompleteAnimation()
{
    if (node->visible)
    {
        if (animation1)
            node->CompleteAnimation(animation1, false);
        if (animation2)
            node->CompleteAnimation(animation2, false);
    }
}

// FUNCTION: PURBLEPLACE 0x010507b4
void FaceFeatureSprite::Cleanup()
{
    FramedAnimation* first = framed1;
    face = 0;
    animation = 0;
    soundId = 0;
    delete first;
    framed1 = 0;
    FramedAnimation* second = framed2;
    delete second;
    framed2 = 0;
    if (node)
    {
        node->DeleteSelf();
        node = 0;
    }
    if (icon)
    {
        icon->DeleteSelf();
        icon = 0;
    }
    delete[] name;
    name = 0;
}
// FUNCTION: PURBLEPLACE 0x01050814
void FaceFeatureSprite::Show(bool animate)
{
    static_cast<NodeSprite*>(node)->SetAnimation(0, true, true);
    node->SetVisible(true);
    static_cast<NodeSprite*>(node)->SetAlpha(255);
    if (framed2)
        framed2->Hide();
    if (framed1)
        framed1->Hide();
    if (animation && animate)
    {
        node->SetScale(0);
        node->SetAnimationTime(animation, 0.0f);
        node->ResumeAnimation(animation);
        if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
            node->CompleteAnimation(animation, false);
        if (soundId)
            GameAudio::PlaySoundProto(soundId, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x010508bd
void FaceFeatureSprite::Hide()
{
    node->SetVisible(false);
    if (animation)
    {
        node->StopAnimation(animation);
        node->SetAnimationTime(animation, 0.0f);
        GameAudio::StopSound(8, 0);
    }
    if (framed1)
        framed1->Hide();
    if (framed2)
        framed2->Hide();
}
// FUNCTION: PURBLEPLACE 0x01050910
__declspec(noinline) bool FaceFeatureSprite::HasWinAnimation()
{
    return framed2 != 0;
}

// FUNCTION: PURBLEPLACE 0x01050919
__declspec(noinline) bool FaceFeatureSprite::IsVisible()
{
    return node->visible;
}

// FUNCTION: PURBLEPLACE 0x01050920
__declspec(noinline) unsigned int FaceFeatureSprite::PlayWinAnimation()
{
    if (!node->visible || !framed2)
        return 0;
    if (framed1)
        framed1->Hide();
    static_cast<NodeSprite*>(node)->SetAlpha(0);
    framed2->Show();
    return 1;
}

// FUNCTION: PURBLEPLACE 0x0105095b
__declspec(noinline) void FaceFeatureSprite::CompleteWinAnimation()
{
    if (framed2)
        framed2->CompleteAnimation();
}
// FUNCTION: PURBLEPLACE 0x01050968
void FaceFeatureSprite::OnFramedAnimStopped(FramedAnimation* animation)
{
    if (animation == framed2)
    {
        static_cast<NodeSprite*>(node)->SetAlpha(255);
        framed2->Hide();
        face->OnWinAnimationDone();
    }
    else if (animation == framed1)
    {
        static_cast<NodeSprite*>(node)->SetAlpha(255);
        framed1->Hide();
    }
}
// FUNCTION: PURBLEPLACE 0x010509b6
void FaceFeatureSprite::HandleEvent(Event* event)
{
    if (!event)
        return;
    if (event->type == Event::MouseRelease)
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
        if (mouse->button == 0)
            g_pBuildAPurbleGame->featureSet->OnFaceClicked(name);
    }
    else if (event->type == Event::AnimationComplete)
    {
        Event_Animation* animationEvent = static_cast<Event_Animation*>(event);
        if (animationEvent->animationId == static_cast<unsigned int>(animation) && framed1 &&
            g_pPurblePlaceManager->settings->GetPlayAnimations() == true)
        {
            static_cast<NodeSprite*>(node)->SetAlpha(0);
            framed1->Show();
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01050ad7
bool FramedAnimation::BindTween(const XmlNode* node, const wchar_t* path, NodeSprite* sprite, unsigned int* animation)
{
    if (!node || !path || !animation)
        return false;
    wchar_t* text = node->GetXmlStringAlloc(path);
    if (!text)
        return false;
    unsigned int state = ResourceAnimation::Create(text, static_cast<unsigned int>(wcslen(text)) + 1);
    if (!state)
    {
        Log(0x40001u, L"FaceFeatureSprite::BindTween - Unable to load the win animation");
        delete[] text;
        return false;
    }
    unsigned int id = sprite->AddAnimation(state, false);
    *animation = id;
    if (!id)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::BindFramedAnimation",
            L"Unable to attach framed animation to feature sprite");
        Cleanup();
        return false;
    }
    sprite->StopAnimation(id);
    delete[] text;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01050b8b
void FramedAnimation::HandleEvent(Event* event)
{
    if (!event)
        return;
    switch (event->type)
    {
    case Event::AnimationFrame:
    {
        Event_AnimationFrame* frame = static_cast<Event_AnimationFrame*>(event);
        unsigned int index = wcstoul(frame->text, 0, 10);
        node->SetAnimation(index, true, true);
        break;
    }
    case Event::AnimationComplete:
    {
        if (counter > 0)
        {
            --counter;
        }
        else
        {
            Log(0x40001u, L"FramedAnimation::HandleEvent() - Animation counter reached zero prematurely");
        }
        if (!counter)
            owner->OnFramedAnimStopped(this);
        break;
    }
    }
}
// FUNCTION: PURBLEPLACE 0x01050bf6
bool FramedAnimation::Init(const XmlNode* node, const wchar_t* name, FaceFeatureSprite* owner)
{
    this->owner = owner;
    unsigned int length = static_cast<unsigned int>(wcslen(name));
    wchar_t animationPath[64] = L"/";
    wcsncat_s(animationPath, 0x40, name, length);
    wcsncat_s(animationPath, 0x40, L"Animation", 9);
    wchar_t spritePath[64] = L"/";
    wcsncat_s(spritePath, 0x40, name, length);
    wcsncat_s(spritePath, 0x40, L"Sprite", 6);
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FramedAnimation::Init",
            "Missing <Desc> node in FaceFeatureSprite xml");
        Cleanup();
        return false;
    }
    const XmlNode* animNode = desc->XPathElementSearchSingle(animationPath);
    if (!animNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FramedAnimation::Init", L"Unable to find animation node");
        Cleanup();
        return false;
    }
    NodeBase* parent = owner->node;
    this->node = PurblePlaceUILoader::LoadGraphic(node, parent, spritePath);
    if (!this->node)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FramedAnimation::Init", L"Unable to load animation sprite");
        Cleanup();
        return false;
    }
    this->node->AddListener(this);
    soundId = node->GetXmlUInt(L"/SoundID", 0);
    if (!BindTween(animNode, L"/Filename", this->node, &animation1))
    {
        Log(0x40001u, L"FramedAnimation::Init() - Unable to attach framed animation to animation sprite");
        Cleanup();
        return false;
    }
    if (animNode->XPathElementSearchSingle(L"/MotionTween") &&
        !BindTween(animNode, L"/MotionTween", this->node, &animation2))
    {
        Log(0x40001u, L"FramedAnimation::Init() - Unable to attach framed animation to animation sprite");
        Cleanup();
        return false;
    }
    this->node->SetVisible(false);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01050dd2
bool FaceFeatureSprite::Init(const XmlNode* node, Face* face)
{
    if (!node || !face)
    {
        Log(0x40001u, L"FaceFeatureSprite::Init() - One or more parameters are null");
        return false;
    }
    this->face = face;
    wchar_t* nodeName = node->GetNodeName();
    name = nodeName;
    if (!nodeName)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::Init", "Missing feature name");
        Cleanup();
        return false;
    }
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::Init",
            "Missing <Desc> node in FaceFeatureSprite xml");
        Cleanup();
        return false;
    }
    soundId = desc->GetXmlUInt(L"/SoundID", 0);
    NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(node, face->container, 0);
    this->node = graphic;
    if (!graphic)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::Init",
            "Unable to load the sprite for the face feature");
        Cleanup();
        return false;
    }
    Face::ScaleSprite(face->scale, graphic);
    if (face->scale != 100)
        return true;
    NodeBase* icon = PurblePlaceUILoader::LoadGraphic(node, face->container, L"/IconSprite");
    this->icon = icon;
    if (!icon)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::Init",
            "Unable to load the icon for the face feature");
        Cleanup();
        return false;
    }
    icon->SetVisible(false);
    this->node->AddListener(this);
    unsigned int animation = face->inflateAnimation;
    if (animation)
    {
        unsigned int id = this->node->AddAnimation(animation, false);
        this->animation = id;
        if (!id)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureSprite::Init",
                L"Unable to attach inflate animation to feature");
            Cleanup();
            return false;
        }
        this->node->StopAnimation(id);
    }
    if (desc->XPathElementSearchSingle(L"/WinAnimation"))
    {
        FramedAnimation* framed = new FramedAnimation();
        framed2 = framed;
        if (!framed->Init(node, L"Win", this))
        {
            Log(0x40001u, L"FaceFeatureSprite::Init() -", L"Unable to create the framed win animation");
            Cleanup();
            return false;
        }
    }
    if (desc->XPathElementSearchSingle(L"/ShowAnimation"))
    {
        FramedAnimation* framed = new FramedAnimation();
        framed1 = framed;
        if (!framed->Init(node, L"Show", this))
        {
            Log(0x40001u, L"FaceFeatureSprite::Init() -", L"Unable to create the framed show animation");
            Cleanup();
            return false;
        }
    }
    return true;
}
