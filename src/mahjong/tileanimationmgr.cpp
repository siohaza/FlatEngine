#include "tileanimationmgr.h"
#include "../purbleplace/nodebase.h"
#include "../purbleplace/state.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/widgets.h"
#include "gamesolitaire.h"
#include "tileinfo.h"
#include "tilegrid.h"
#include "solitairetileinfo.h"
#include <math.h>
#include <stdlib.h>

void __stdcall Engine_ResetTimer();
#include "../runtime/oberlib/str.h"
#include "../purbleplace/xmlnode.h"

int __stdcall GetRandom(int min, int max);

// GLOBAL: MAHJONG 0x01075868
float g_trailLife;
// GLOBAL: MAHJONG 0x0107586c
float g_trailRate;
// GLOBAL: MAHJONG 0x01075870
bool g_trailLoaded;
// GLOBAL: MAHJONG 0x01075874
float g_explosionLife;
// GLOBAL: MAHJONG 0x01075878
float g_explosionRate;
// GLOBAL: MAHJONG 0x0107587c
bool g_explosionLoaded;

// FUNCTION: MAHJONG 0x0101a016
void TileAnimationMgr::Reset()
{
    for (int i = 0; i < 2; ++i)
    {
        m_playing[i] = false;
        m_played[i] = false;
    }
}

// FUNCTION: MAHJONG 0x0101a028
void TileAnimationMgr::SetAnimationTypePlaying(ETileAnimationType type, bool playing)
{
    Str name;
    switch (type)
    {
    case 0:
        name = L"Match";
        break;
    case 1:
        name = L"Win";
        break;
    default:
    {
        Str error;
        error.Format(L"Animation type not found [%d]", type);
        return;
    }
    }
    if (!playing && m_playing[type])
        m_played[type] = true;
    m_playing[type] = playing;
}

// FUNCTION: MAHJONG 0x0101a0b9
bool TileAnimationMgr::IsAnimationPlaying(ETileAnimationType type) const
{
    return m_playing[type];
}

// FUNCTION: MAHJONG 0x0101a0c9
bool TileAnimationMgr::IsAnyAnimationPlaying() const
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (m_playing[i])
            return true;
    }
    return false;
}

// FUNCTION: MAHJONG 0x0101a0de
void __stdcall FireworkUpdate(float time, NodeEmitter* emitter, bool streak, bool trail)
{
    Particle* particle = emitter->current;
    if (!trail)
    {
        int r = rand();
        if (streak)
        {
            particle->velocityX = static_cast<double>(r % 30 + 79) * 0.009999999776482582 * particle->velocityX;
            particle->velocityY = static_cast<double>(rand() % 30 + 79) * 0.009999999776482582 * particle->velocityY;
        }
        else
        {
            particle->velocityX = static_cast<double>(r % 40 + 74) * 0.009999999776482582 * particle->velocityX;
            particle->velocityY = static_cast<double>(rand() % 40 + 74) * 0.009999999776482582 * particle->velocityY;
        }
        particle->velocityY = particle->velocityY + 0.25;
    }
    else
    {
        particle->velocityY = particle->velocityY + 0.12999999523162842;
    }
    particle->x = particle->velocityX + particle->x;
    float oldY = particle->y;
    particle->y = oldY + particle->velocityY;
    if (streak)
    {
        float length = (particle->velocityX * particle->velocityX) + (particle->velocityY * particle->velocityY);
        length = static_cast<float>(sqrt(static_cast<double>(length)));
        particle->height = length * 2.0f + 4.0f;
    }
    float alphaScale = particle->remaining;
    particle->alpha = 255;
    if (alphaScale < 0.333)
        particle->alpha = static_cast<int>(particle->remaining * 765.0);
    if (streak)
    {
        float absVx = fabs(particle->velocityX);
        if (absVx < 0.0001)
            particle->rotation = 3.1415901f;
        else
            particle->rotation =
                static_cast<float>(atan(particle->velocityY / particle->velocityX) + 1.5707950592041016);
    }
    else
    {
        particle->rotation = static_cast<double>(rand() % 200) * 0.031415898352861404;
    }
    g_pRenderManager->MarkSceneDirty();
}

// FUNCTION: MAHJONG 0x0101a259
TileAnimationMgr::TileAnimationMgr()
    : m_matchAnimationCount(0), m_winAnimationCount(0), m_finishedAnimationCount(0), m_node(0)
{
    Reset();
}

// FUNCTION: MAHJONG 0x0101a287
void TileAnimationMgr::Init(UICanvas*)
{
    Str path(L"UI/Board/animations/starsAnimDefine.xml");
    m_starAnimation = ResourceAnimation::Create(path.text, path.length + 1);
    path = L"UI/Board/animations/flameAnimDefine.xml";
    m_flameAnimation = ResourceAnimation::Create(path.text, path.length + 1);
    path = L"UI/Board/animations/flowersAnimDefine.xml";
    m_flowerAnimation = ResourceAnimation::Create(path.text, path.length + 1);
    path = L"UI/Board/animations/bubblesAnimDefine.xml";
    m_bubbleAnimation = ResourceAnimation::Create(path.text, path.length + 1);
    Reset();
    m_node = NodeBase::CreateFromType(L"Base", 0, true);
    NodeBase* flame = NodeBase::Create(L"UI/Board/animations/flameAnim.xml", GameSolitaire::G->m_scene);
    if (flame)
    {
        static_cast<NodeSprite*>(flame)->Pin();
        flame->DeleteSelf();
        Engine_ResetTimer();
    }
}

// FUNCTION: MAHJONG 0x0101a364
void TileAnimationMgr::PlayWinAnimation()
{
    m_fireworkDelay = 0.0f;
    m_winAnimationElapsed = 0.0f;
    SetAnimationTypePlaying(TileAnimationWin, true);
}

// FUNCTION: MAHJONG 0x0101a376
void TileAnimationMgr::PlayTileRemoveAnimation(unsigned int index)
{
    TileGrid* grid = GameSolitaire::G->m_tileGrid;
    if (!grid->m_effectsEnabled)
        return;
    int x;
    int y;
    grid->m_tiles.data[index]->m_mainSprite->GetLayoutLocation(&x, &y);
    NodeSprite* sprite;
    unsigned int animation;
    int offsetY;
    if (TileInfo::GetSuitFromId(GameSolitaire::G->m_tileGrid->m_tiles.data[index]->id) == TileSuitDragon)
    {
        if (!GameSolitaire::G->m_options.effectiveAnimations)
            return;
        if (GameSolitaire::G->m_options.tileAppearance == 2)
        {
            sprite = static_cast<NodeSprite*>(
                NodeBase::Create(L"UI/Board/animations/bubblesAnim.xml", GameSolitaire::G->m_scene));
            animation = m_bubbleAnimation;
        }
        else
        {
            sprite = static_cast<NodeSprite*>(
                NodeBase::Create(L"UI/Board/animations/flameAnim.xml", GameSolitaire::G->m_scene));
            animation = m_flameAnimation;
        }
        sprite->SetPosition(x - 16, sprite->y);
        offsetY = y - 47;
    }
    else if (TileInfo::GetSuitFromId(GameSolitaire::G->m_tileGrid->m_tiles.data[index]->id) == TileSuitFlower)
    {
        if (!GameSolitaire::G->m_options.effectiveAnimations)
            return;
        sprite = static_cast<NodeSprite*>(
            NodeBase::Create(L"UI/Board/animations/flowersAnim.xml", GameSolitaire::G->m_scene));
        animation = m_flowerAnimation;
        sprite->SetPosition(x - 42, sprite->y);
        offsetY = y - 35;
    }
    else
    {
        if (!GameSolitaire::G->m_options.effectiveAnimations)
            return;
        sprite =
            static_cast<NodeSprite*>(NodeBase::Create(L"UI/Board/animations/starsAnim.xml", GameSolitaire::G->m_scene));
        animation = m_starAnimation;
        sprite->SetPosition(x - 42, sprite->y);
        offsetY = y - 35;
    }
    sprite->SetPosition(sprite->x, offsetY);
    sprite->Pin();
    sprite->SetVisible(true);
    sprite->animating = false;
    sprite->looping = false;
    sprite->hitTestEnabled = false;
    sprite->SetCurrentFrame(1);
    sprite->interactive = true;
    sprite->AddListener(this);
    sprite->SetMaterial(1);
    unsigned int handle = sprite->AddAnimation(animation, false);
    sprite->ResumeAnimation(handle);
    m_nodes.Add(static_cast<NodeBase*>(sprite));
    SetAnimationTypePlaying(TileAnimationRemove, true);
}

// FUNCTION: MAHJONG 0x0101a504
void __stdcall StreakUpdate(float time, NodeEmitter* emitter)
{
    FireworkUpdate(time, emitter, true, false);
}

// FUNCTION: MAHJONG 0x0101a520
void __stdcall PointUpdate(float time, NodeEmitter* emitter)
{
    FireworkUpdate(time, emitter, false, false);
}

// FUNCTION: MAHJONG 0x0101a53c
void __stdcall TrailUpdate(float time, NodeEmitter* emitter)
{
    FireworkUpdate(time, emitter, false, true);
}

// FUNCTION: MAHJONG 0x0101a558
void __stdcall TrailCreation(NodeEmitter* emitter, float scale)
{
    if (!emitter)
        return;
    if (!g_trailLoaded)
    {
        const XmlNode* config = emitter->config;
        if (!config)
            return;
        g_trailRate = config->GetXmlFloat(L"/rate", 0.0f);
        g_trailLife = config->GetXmlFloat(L"/life", 0.0f);
        g_trailLoaded = true;
    }
    emitter->SetPosition(emitter->x, emitter->y - 11);
    if (!(emitter->elapsed > 1.02f))
    {
        int count = emitter->getParticleCreateCount(g_trailRate);
        float x = static_cast<float>(emitter->x % 16 - 8) * 14.0f;
        for (int i = 0; i < count; ++i)
        {
            Particle* particle = emitter->spawnParticle();
            if (!particle)
                break;
            float life = static_cast<float>((10 - rand() % 20) / 100 + 1) * g_trailLife;
            float elapsed = emitter->elapsed;
            double halfScale = scale * 0.5;
            float startX =
                static_cast<float>(rand() % 8 - 4) + ((1.02f - elapsed) / 1.02f * x - halfScale + particle->originX);
            float startY = static_cast<float>(rand() % 8 - 4) + (particle->originY - halfScale);
            particle->reset(startX, startY, static_cast<float>(rand() % 8 - 4) / 10.0f,
                            static_cast<float>(rand() % 6 + 16) / 2.5f, life, scale, scale);
            particle->start();
        }
    }
}

// FUNCTION: MAHJONG 0x0101a75e
void __stdcall ExplosionCreation(NodeEmitter* emitter, float scale, bool playSound)
{
    if (!emitter)
        return;
    if (!g_explosionLoaded)
    {
        const XmlNode* config = emitter->config;
        if (!config)
            return;
        g_explosionRate = config->GetXmlFloat(L"/rate", 0.0f);
        g_explosionLife = config->GetXmlFloat(L"/life", 0.0f);
        g_explosionLoaded = true;
    }
    if (emitter->elapsed < 1.02f || emitter->elapsed > 1.0599999f)
        return;
    {
        if (playSound)
        {
            GameSolitaire::G->PlaySound(static_cast<ESoundId>(0xF));
            if (!emitter->active.count)
            {
                switch (rand() % 3)
                {
                case 0:
                    GameSolitaire::G->PlaySound(static_cast<ESoundId>(0x10));
                    break;
                case 1:
                    GameSolitaire::G->PlaySound(static_cast<ESoundId>(0x11));
                    break;
                }
            }
        }
        for (int spawned = 0; spawned < g_explosionRate; ++spawned)
        {
            Particle* particle = emitter->spawnParticle();
            if (!particle)
                break;
            float life = static_cast<float>((10 - rand() % 20) / 100 + 1) * g_explosionLife;
            double halfScale = scale * 0.5;
            float startX = static_cast<float>(rand() % 8 - 4) + (particle->originX - halfScale);
            float startY = static_cast<float>(rand() % 8 - 4) + (particle->originY - halfScale);
            float vx = static_cast<float>(rand() % 50 - 25);
            float vy = static_cast<float>(rand() % 50 - 25);
            float length = vy * vy + vx * vx;
            length = static_cast<float>(sqrt(static_cast<double>(length)));
            if (length > 25.0f)
            {
                vx *= 0.5f;
                vy *= 0.5f;
            }
            vy -= 2.0f;
            particle->reset(startX, startY, vx, vy, life, scale, scale);
            particle->start();
        }
    }
}

// FUNCTION: MAHJONG 0x0101a9bd
void TileAnimationMgr::KillAllAnimations(bool killEffects)
{
    if (killEffects)
    {
        for (unsigned int i = 0; i < m_nodes.count; ++i)
        {
            m_nodes.data[i]->RemoveAllAnimations();
            m_nodes.data[i]->SetVisible(false);
            m_nodes.data[i]->DeleteSelf();
        }
        m_nodes.count = 0;
    }
    if (m_node)
        m_node->DeleteAllChildren();
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (killEffects || i != 0)
        {
            m_played[i] = m_playing[i];
            m_playing[i] = false;
        }
    }
}

// FUNCTION: MAHJONG 0x0101aa30
void TileAnimationMgr::HandleEvent(Event* event)
{
    int type = event->type;
    switch (type)
    {
    case 4:
        if (m_playing[1])
            KillAllAnimations(true);
        g_pRenderManager->Render(true);
        break;
    case 0xC:
    {
        unsigned int frame = static_cast<unsigned int>(wcstoul(static_cast<Event_AnimationFrame*>(event)->text, 0, 10));
        static_cast<NodeSprite*>(event->sender)->SetAnimation(frame, true, true);
        break;
    }
    case 0xD:
        for (unsigned int i = 0; i < m_nodes.count; ++i)
        {
            if (m_nodes.data[i] == event->sender)
            {
                m_nodes.Remove(i);
                event->sender->RemoveAllAnimations();
                event->sender->SetVisible(false);
                event->sender->DeleteSelf();
                if (m_nodes.count == 0)
                    SetAnimationTypePlaying(TileAnimationRemove, false);
            }
        }
        break;
    case 0xE:
        return;
    case 0x10:
        static_cast<Event_FocusCheck*>(event)->accepted = static_cast<char>(type - 0x10);
        break;
    }
}

// FUNCTION: MAHJONG 0x0101ab04
void __stdcall PointTrailCreation(NodeEmitter* emitter)
{
    TrailCreation(emitter, 6.0f);
}

// FUNCTION: MAHJONG 0x0101ab1f
void __stdcall SparkTrailCreation(NodeEmitter* emitter)
{
    TrailCreation(emitter, 10.0f);
}

// FUNCTION: MAHJONG 0x0101ab3a
void __stdcall BlobTrailCreation(NodeEmitter* emitter)
{
    TrailCreation(emitter, 24.0f);
}

// FUNCTION: MAHJONG 0x0101ab55
void __stdcall BlobExplosionCreation(NodeEmitter* emitter)
{
    ExplosionCreation(emitter, 24.0f, false);
}

// FUNCTION: MAHJONG 0x0101ab72
void __stdcall SparkExplosionCreation(NodeEmitter* emitter)
{
    ExplosionCreation(emitter, 6.0f, false);
}

// FUNCTION: MAHJONG 0x0101ab8f
void __stdcall StreakExplosionCreation(NodeEmitter* emitter)
{
    ExplosionCreation(emitter, 2.5f, true);
}

// FUNCTION: MAHJONG 0x0101abac
void TileAnimationMgr::Cleanup()
{
    KillAllAnimations(true);
    m_matchAnimationCount = 0;
    m_winAnimationCount = 0;
    m_finishedAnimationCount = 0;
}

// FUNCTION: MAHJONG 0x0101abc5
void TileAnimationMgr::CreateFireworkEffect()
{
    int color1 = 4460805;
    int color2 = 10040098;
    int color3 = 11176038;
    switch (rand() % 6)
    {
    case 1:
        color1 = 2232712;
        color2 = 5583769;
        color3 = 8939178;
        break;
    case 2:
        color1 = 5574997;
        color2 = 7811959;
        color3 = 10053273;
        break;
    case 3:
        color1 = 1127219;
        color2 = 3372919;
        color3 = 6723993;
        break;
    case 4:
        color1 = 3355397;
        color2 = 7829282;
        color3 = 10066278;
        break;
    case 0:
        color1 = 1131525;
        color2 = 10066227;
        color3 = 8956518;
        break;
    default:
        break;
    }
    int x = rand() % 500 + 100;
    int y = rand() % 150 + 430;

    NodeEmitter* blob = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\BlobEmitter.xml", m_node));
    blob->ForceLoadResources(false);
    blob->onUpdate = TrailUpdate;
    blob->SetMaterial(2);
    blob->localOrigin = true;
    blob->SetPosition(x, y);
    blob->SetVisible(true);
    blob->setState(NodeEmitter::Running);
    blob->onCreate = SparkTrailCreation;
    blob->color = color2;

    NodeEmitter* sparkle = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\SparkleEmitter.xml", m_node));
    sparkle->ForceLoadResources(false);
    sparkle->onUpdate = TrailUpdate;
    sparkle->SetMaterial(2);
    sparkle->localOrigin = true;
    sparkle->SetPosition(x, y);
    sparkle->SetVisible(true);
    sparkle->setState(NodeEmitter::Running);
    sparkle->onCreate = PointTrailCreation;
    sparkle->color = color3;

    NodeEmitter* blob2 = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\BlobEmitter.xml", m_node));
    blob2->ForceLoadResources(false);
    blob2->onUpdate = TrailUpdate;
    blob2->SetMaterial(2);
    blob2->localOrigin = true;
    blob2->SetPosition(x, y);
    blob2->SetVisible(true);
    blob2->setState(NodeEmitter::Running);
    blob2->onCreate = BlobTrailCreation;
    blob2->color = color1;

    NodeEmitter* blob3 = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\BlobEmitter.xml", m_node));
    blob3->ForceLoadResources(false);
    blob3->onUpdate = PointUpdate;
    blob3->SetMaterial(2);
    blob3->localOrigin = true;
    y -= 340;
    blob3->SetPosition(x, y);
    blob3->SetVisible(true);
    blob3->setState(NodeEmitter::Running);
    blob3->onCreate = BlobExplosionCreation;
    blob3->color = color1;

    NodeEmitter* sparkle2 = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\SparkleEmitter.xml", m_node));
    sparkle2->ForceLoadResources(false);
    sparkle2->onUpdate = PointUpdate;
    sparkle2->SetMaterial(2);
    sparkle2->localOrigin = true;
    sparkle2->SetPosition(x, y);
    sparkle2->SetVisible(true);
    sparkle2->setState(NodeEmitter::Running);
    sparkle2->onCreate = SparkExplosionCreation;
    sparkle2->color = color3;

    NodeEmitter* streak = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\fireworks\\StreakEmitter.xml", m_node));
    streak->ForceLoadResources(false);
    streak->onUpdate = StreakUpdate;
    streak->SetMaterial(2);
    streak->localOrigin = true;
    streak->SetPosition(x, y);
    streak->SetVisible(true);
    streak->setState(NodeEmitter::Running);
    streak->onCreate = StreakExplosionCreation;
    streak->color = color3;
}
// FUNCTION: MAHJONG 0x0101aef3
void TileAnimationMgr::UpdateAnimations(float time)
{
    if (!m_playing[1])
        return;
    if (m_winAnimationElapsed != -1.0f)
        m_winAnimationElapsed += time;
    if (m_winAnimationElapsed >= 15.0)
    {
        GameSolitaire::G->ShowTip(Str(L"ClickToSkipFireworks"));
        m_winAnimationElapsed = -1.0f;
    }
    if (m_fireworkDelay > 0.0f)
        m_fireworkDelay -= time;
    if (m_fireworkDelay <= 0.0f)
    {
        CreateFireworkEffect();
        m_fireworkDelay = GetRandom(50, 500) / 1000.0f;
    }
    unsigned int count = m_node->children.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        NodeBase* child = m_node->GetChild(count - i - 1);
        if (static_cast<NodeEmitter*>(child)->elapsed > 3.0f)
        {
            --count;
            child->DeleteSelf();
        }
    }
}

// FUNCTION: MAHJONG 0x0101afd8
TileAnimationMgr::~TileAnimationMgr()
{
    Cleanup();
}

// FUNCTION: MAHJONG 0x0101b04e
bool TileAnimationMgr::HasAnyAnimationPlayed()
{
    bool result = false;
    int i = 0;
    do
    {
        if (i >= 2)
            break;
        result = m_played[i];
        ++i;
    } while (!result);
    return result;
}

// FUNCTION: MAHJONG 0x0101b061
TileAnimationInfo::TileAnimationInfo(int tileIndex, float delay, int fromX, int fromY, int toX, int toY) throw()
{
    this->tileIndex = tileIndex;
    this->fromX = static_cast<float>(fromX);
    currentY = static_cast<float>(fromY);
    this->toX = toX;
    this->toY = toY;
    this->delay = delay;
    velocityY = 200.0f;
    accelerationX = 0.0f;
    accelerationY = 0.0f;
    if (fromX != toX)
        accelerationX = fromX < toX ? 1500.0f : -1500.0f;
    if (fromY != toY)
        accelerationY = fromY < toY ? 1500.0f : -1500.0f;
}
