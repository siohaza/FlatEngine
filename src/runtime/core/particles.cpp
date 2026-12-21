#include "widgets.h"
#include "engine.h"
#include "../oberlib/logging.h"
#include "xmlnode.h"
#include "../oberengine/sheet.h"
#include <d3d9.h>
#include <math.h>
#include <stdlib.h>

#pragma intrinsic(fabs, atan)

Particle::Particle(NodeEmitter* owner)
    : lifetime(0), remaining(0), emitter(owner), stopped(true), x(0), y(0), velocityX(0), velocityY(0), width(0),
      height(0)
{
}

void Particle::reset(float startX, float startY, float vx, float vy, float life, float w, float h)
{
    alpha = 0;
    stopped = true;
    x = startX;
    y = startY;
    velocityX = vx;
    velocityY = vy;
    lifetime = remaining = life;
    width = w;
    height = h;
    rotation = 0;
}

void Particle::start()
{
    stopped = false;
}
void Particle::stop()
{
    stopped = true;
}

void Particle::update(float deltaTime)
{
    if (stopped)
        return;
    if (deltaTime > remaining)
        deltaTime = remaining;
    remaining -= deltaTime;
    if (remaining <= 0)
    {
        remaining = 0;
        stop();
    }
    alpha = lifetime > 0 ? static_cast<int>(remaining / lifetime * 255.0) : 0;
    if (emitter->onUpdate)
    {
        emitter->onUpdate(deltaTime, emitter);
        return;
    }

    if (emitter->fade)
        emitter->fade(emitter, &alpha);
    if (emitter->move)
    {
        emitter->move(emitter, deltaTime, &x, &y);
        return;
    }
    float ax = 0, ay = 0;
    if (emitter->acceleration)
        emitter->acceleration(emitter, x, y, velocityX, velocityY, &ax, &ay);
    velocityX += ax * deltaTime;
    velocityY += ay * deltaTime;
    x += velocityX * deltaTime;
    y += velocityY * deltaTime;
}

void Particle::getQuad(int baseX, int baseY, int* out)
{
    if (!out)
        return;
    out[0] = static_cast<int>(floorf(x)) + baseX;
    out[1] = static_cast<int>(floorf(y)) + baseY;
    out[2] = static_cast<int>(floorf(x + width)) + baseX;
    out[3] = static_cast<int>(floorf(y + height)) + baseY;
}

NodeEmitter::NodeEmitter()
    : config(0), elapsed(0), lastSpawn(0), acceleration(0), move(0), onCreate(0), fade(0), current(0),
      hitTestEnabled(0), localOrigin(false), state(Stopped), onUpdate(0)
{
    types.Add(EmitterNode);
}

NodeEmitter::~NodeEmitter()
{
    for (unsigned int i = 0; i < active.count; ++i)
        delete active.data[i];
    for (unsigned int i = 0; i < recycled.count; ++i)
        delete recycled.data[i];
}

bool NodeEmitter::Load(const XmlNode* xml)
{
    if (!xml)
        return true;
    config = xml;
    wchar_t* spritePath = xml->GetXmlStringAlloc(L"/Sprite");
    if (!spritePath)
    {
        Log(0x100u, L"NodeEmitter::Load() - Emitter is missing its sprite.");
        return false;
    }
    const XmlNode* sprite = g_pXmlManager ? g_pXmlManager->GetXml(spritePath) : 0;
    delete[] spritePath;
    if (!sprite)
        return false;
    if (!NodeSprite::Load(sprite))
        return false;
    return true;
}

void NodeEmitter::Update(float deltaTime)
{
    EmitterState next = onRun(state, deltaTime);
    if (next != state)
    {
        state = next;
        onEnter(state);
    }
    NodeSprite::Update(deltaTime);
}

NodeBase* NodeEmitter::HitTest(int x, int y, bool includeHidden)
{
    if (hitTestEnabled)
        return NodeBase::HitTest(x, y, includeHidden);
    return 0;
}

void NodeEmitter::onEnter(EmitterState next)
{
    if (next == Stopped)
    {
        elapsed = 0.0f;
        for (unsigned int i = 0; i < active.count; ++i)
        {
            active.data[i]->stop();
            recycled.Add(active.data[i]);
        }
        active.RemoveAll();
    }
}

void NodeEmitter::Render(unsigned int layer)
{
    if (!g_pRenderManager || g_pRenderManager->suppressSprites)
        return;
    if (!TreeVisible() || state == Stopped)
        return;
    if (!active.count)
        return;
    if (renderLayer != layer)
    {
        NodeBase::Render(layer);
        return;
    }
    if (g_pRenderManager->device && animations && animationIndex >= 0 &&
        static_cast<unsigned int>(animationIndex) < animationCount)
    {
        IDirect3DDevice9& device = *g_pRenderManager->device;
        NodeSprite::Animation& clip = animations[animationIndex];
        NodeSprite::Animation::Texture* texture = clip.texture;
        if (texture)
        {
            if (!texture->sheet && texture->path && g_pXmlManager)
                texture->sheet = g_pXmlManager->LoadSheet(device, texture->path);
            SheetTexture* sheet = texture->sheet;
            if (sheet && clip.framesPerRow && sheet->width && sheet->height && sourceWidth && sourceHeight)
            {
                unsigned int frameCount = clip.frameCount ? clip.frameCount : 1;
                unsigned int frame = min(currentFrame, frameCount - 1);
                unsigned int border = clip.filtered ? 1 : 0;
                unsigned int strideX = sourceWidth + 2 * border;
                unsigned int strideY = sourceHeight + 2 * border;
                unsigned int column = frame % clip.framesPerRow;
                unsigned int row = frame / clip.framesPerRow;
                if (clip.sheetX < sheet->width && clip.sheetY < sheet->height &&
                    column < (sheet->width - clip.sheetX) / strideX && row < (sheet->height - clip.sheetY) / strideY)
                {
                    unsigned int sx = clip.sheetX + border + column * strideX;
                    unsigned int sy = clip.sheetY + border + row * strideY;
                    float u0 = static_cast<float>(sx) / sheet->width;
                    float v0 = static_cast<float>(sy) / sheet->height;
                    float u1 = static_cast<float>(sx + sourceWidth) / sheet->width;
                    float v1 = static_cast<float>(sy + sourceHeight) / sheet->height;
                    int baseX = localOrigin ? left : 0;
                    int baseY = localOrigin ? top : 0;
                    for (unsigned int i = 0; i < active.count; ++i)
                    {
                        Particle* particle = active.data[i];
                        if (!particle || particle->stopped || !particle->alpha)
                            continue;
                        int quad[4];
                        particle->getQuad(baseX, baseY, quad);
                        OberEngine::DrawSheetRect(device, *sheet, quad[0], quad[1], quad[2], quad[3], particle->alpha,
                                                  color, particle->rotation, false, u0, v0, u1, v1, materialClass == 2);
                    }
                }
            }
        }
    }
    NodeBase::Render(layer);
}

Particle* NodeEmitter::findDeadParticle()
{
    return recycled.count ? recycled.data[--recycled.count] : 0;
}

int NodeEmitter::getParticleCreateCount(float rate)
{
    float value = (elapsed - lastSpawn) * rate;
    if (value <= 0.0f)
        return 0;
    float lower = floorf(value);
    float upper = ceilf(value);
    float lowerDistance = value - lower;
    float upperDistance = upper - value;
    return static_cast<int>(lowerDistance > upperDistance ? upper : lower);
}

Particle* NodeEmitter::spawnParticle()
{
    Particle* particle = findDeadParticle();
    if (!particle)
    {
        if (active.count >= 70000)
            return 0;
        particle = new Particle(this);
        if (!particle)
            return 0;
    }
    if (localOrigin)
    {
        particle->originX = (right - left) * 0.5f;
        particle->originY = (bottom - top) * 0.5f;
    }
    else
    {
        particle->originX = static_cast<float>(left + (right - left) / 2);
        particle->originY = static_cast<float>(top + (bottom - top) / 2);
    }
    active.Add(particle);
    lastSpawn = elapsed;
    return particle;
}

void NodeEmitter::setState(EmitterState next)
{
    state = next;
    onEnter(next);
}

bool NodeEmitter::doRunning(float deltaTime)
{
    if (!visible)
        return active.count != 0;
    if (state == Running && onCreate)
        onCreate(this);
    for (unsigned int i = 0; i < active.count;)
    {
        current = active.data[i];
        if (current->stopped)
        {
            active.data[i] = active.data[--active.count];
            recycled.Add(current);
        }
        else
        {
            current->update(deltaTime);
            ++i;
        }
    }
    return true;
}

NodeEmitter::EmitterState NodeEmitter::onRun(EmitterState previous, float deltaTime)
{
    if (previous == Draining || previous == Running)
    {
        if (!doRunning(deltaTime))
            return Finished;
        elapsed += deltaTime;
    }
    return previous;
}
