#include "widgets_internal.h"

static __forceinline void ConfigureSparkEmitter(NodeEmitter* emitter)
{
    emitter->onUpdate = ParticleUpdate;
    emitter->SetMaterial(1);
    emitter->localOrigin = false;
    emitter->SetPosition(-10, -10);
    emitter->setState(NodeEmitter::Running);
    emitter->onCreate = ParticlePaperCreation;
}

// FUNCTION: PURBLEPLACE 0x01066536
Sparks::Sparks(int destX, int destY, int sourceX, int sourceY, Card* card, bool enhancedEffect)
{
    enhanced = enhancedEffect;
    target = card;
    startX = sourceX + 150;
    startY = sourceY + 2;
    endX = destX + 150;
    endY = destY + 2;
    controlX = endX + (startX - endX) / 2;
    controlY = endY + (startY - endY) / 2;

    root = NodeBase::CreateFromType(ConUI::baseNodeType, g_pConcentrationGame->gameRoot, true);
    gold = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\Concentration\\Emitter_gold.xml", root));
    white = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\Concentration\\Emitter_white.xml", root));
    ConfigureSparkEmitter(gold);
    ConfigureSparkEmitter(white);
    frame = 0;
}

// FUNCTION: PURBLEPLACE 0x0106668d
bool Sparks::Update()
{
    if (++frame < 15)
    {
        double fraction = frame / 15.0;
        if (fraction < 0.0)
            fraction = 0.0;
        if (fraction > 1.0)
            fraction = 1.0;

        NodeBase* node = root;
        double inverse = 1.0 - fraction;
        double inverseSq = inverse * inverse;
        double cross = (inverse + inverse) * fraction;
        double sq = fraction * fraction;
        double y = controlY * cross + startY * inverseSq + endY * sq;
        if (!node)
            return false;
        double x = sq * endX + inverseSq * startX + cross * controlX;
        node->SetPosition(static_cast<int>(x), node->y);
        root->SetPosition(root->x, static_cast<int>(y));
        return true;
    }
    if (target)
        target->FlipForward();
    return false;
}

CardBacks::~CardBacks() {}
