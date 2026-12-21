#include "widgets.h"
#include "engine.h"
#include "../runtime/oberlib/logging.h"
#include "xmlnode.h"
#include "../runtime/oberengine/sheet.h"
#include <d3d9.h>
#include <math.h>
#include <stdlib.h>

#pragma intrinsic(fabs, atan)

// GLOBAL: PURBLEPLACE 0x010b9680
static float starLifetime;
// GLOBAL: PURBLEPLACE 0x010b9684
static float starRate;
// GLOBAL: PURBLEPLACE 0x010b9688
static bool starInitialized;

// GLOBAL: PURBLEPLACE 0x010ba3c8
static float paperLifetime;

// GLOBAL: PURBLEPLACE 0x010ba3cc
static float paperRate;

// GLOBAL: PURBLEPLACE 0x010ba3d0
static bool paperInitialized;

// FUNCTION: PURBLEPLACE 0x0103de05
void __stdcall ParticleStarCreation(NodeEmitter* emitter)
{
    if (!starInitialized)
    {
        if (!emitter || !emitter->config)
            return;
        const XmlNode* config = emitter->config;
        starRate = config->GetXmlFloat(L"/rate", 0.0f);
        starLifetime = config->GetXmlFloat(L"/life", 0.0f);
        starInitialized = true;
    }
    if (emitter->lastSpawn >= 0.0f)
    {
        Particle* particle = emitter->spawnParticle();
        if (particle)
        {
            float life = (1 + (10 - rand() % 20) / 100) * starLifetime;
            float x = (rand() % 20 - 10) + particle->originX;
            float y = (rand() % 80 - 40) + particle->originY;
            float vy = -(rand() % 90) / 5.0f;
            float vx = (rand() % 150 - 75) / 5.0f;
            particle->reset(x, y, vx, vy, life, 15.0f, 15.0f);
            particle->start();
        }
    }
}
// FUNCTION: PURBLEPLACE 0x0103df61
void __stdcall ParticleStarUpdate(float, NodeEmitter* emitter)
{
    Particle* particle = emitter->current;
    if (particle->remaining < 0.2f)
        particle->alpha = static_cast<int>(particle->remaining * 625.0f);
    float horizontal = static_cast<float>(fabs(static_cast<double>(particle->velocityX)));
    if (horizontal >= 0.0001f)
    {
        float slope = particle->velocityY / particle->velocityX;
        float angle = static_cast<float>(atan(static_cast<double>(slope)));
        particle->rotation = static_cast<float>(angle + 1.570795059204102);
    }
    else
    {
        particle->rotation = 3.1415901f;
    }
    if (particle->lifetime * 30.0f <= 40.0f)
        particle->alpha = 125;
    else
        particle->alpha -= 12;
    g_pRenderManager->MarkSceneDirty();
}
// FUNCTION: PURBLEPLACE 0x010620e4
void __stdcall ParticlePaperCreation(NodeEmitter* emitter)
{
    if (!paperInitialized)
    {
        if (!emitter || !emitter->config)
            return;
        const XmlNode* config = emitter->config;
        paperRate = config->GetXmlFloat(L"/rate", 0.0f);
        paperLifetime = config->GetXmlFloat(L"/life", 0.0f);
        paperInitialized = true;
    }

    for (int i = 0; i < static_cast<unsigned __int64>(paperRate); ++i)
    {
        Particle* particle = emitter->spawnParticle();
        if (!particle)
            break;

        float life = (1 + (10 - rand() % 20) / 100) * paperLifetime;
        float x = (rand() % 20 - 10) + particle->originX;
        float y = (rand() % 80 - 40) + particle->originY;
        float vy = -(rand() % 90) / 5.0f;
        float vx = (rand() % 150 - 75) / 5.0f;
        particle->reset(x, y, vx, vy, life, 15.0f, 15.0f);
        particle->start();
    }
}
// FUNCTION: PURBLEPLACE 0x01062752
void __stdcall ParticleUpdate(float, NodeEmitter* emitter)
{
    Particle* particle = emitter->current;
    if (particle->remaining < 0.2)
        particle->alpha = static_cast<int>(particle->remaining * 1275.0);
    else
        particle->alpha = 125;

    const float pi = 3.14159f;
    float horizontalSpeed = static_cast<float>(fabs(static_cast<double>(particle->velocityX)));
    if (horizontalSpeed < 0.0001)
    {
        particle->rotation = pi;
    }
    else
    {
        float slope = particle->velocityY / particle->velocityX;
        float angle = static_cast<float>(atan(static_cast<double>(slope)));
        particle->rotation = angle + pi / 2.0;
    }
    g_pRenderManager->MarkSceneDirty();
}
