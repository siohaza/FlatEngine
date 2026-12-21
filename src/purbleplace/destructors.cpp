#include <new>
#include "widgets.h"

namespace ConUI
{
extern const wchar_t loaderErrorFormat[];
extern const wchar_t baseNodeType[];
extern const wchar_t pathWidth[];
}

extern const double percentScale;

namespace D3DXTex
{
class CCodecYUV
{
  public:
    virtual void QuantizeColorKey();
};
}
#include "../runtime/oberlib/dialog.h"
#include "nodebase.h"
#include "engine.h"
#include "../runtime/oberlib/logging.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>
#include "serializabledata.h"
#include "audio.h"
#include "comfycakes.h"
#include "board.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>
#include "handlers.h"
#include "buildapurble.h"
#include "tips.h"
#include "concentration.h"
#include "concentrationui.h"
#include "card.h"
#include "conrounddata.h"
#include <math.h>
#include <stdlib.h>

#pragma intrinsic(wcslen)

// FUNCTION: PURBLEPLACE 0x01040aa5
ButtonTool::~ButtonTool()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0104162f
Cake::~Cake()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x010420f7
CakeScreen::~CakeScreen()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01043293
ColorCountWidget::~ColorCountWidget()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0104a6c7
ConveyorBelt::~ConveyorBelt()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0104b023
Curtain::~Curtain()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0104f8ad
Face::~Face()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x010503ef
FaceFeatureButton::~FaceFeatureButton()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01050a20
FaceFeatureSprite::~FaceFeatureSprite()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01050a8a
FramedAnimation::~FramedAnimation()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0105285a
GuessButton::~GuessButton()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x010535c5
HistoryWindow::~HistoryWindow()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01053c86
Layer::~Layer()
{
    CleanupLayer();
}

// FUNCTION: PURBLEPLACE 0x010575be
Shelf::~Shelf()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01057eb4
Stage::~Stage()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01058583
Tool::~Tool()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01058b21
ToolBatter::~ToolBatter()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0105951d
ToolDecoration::~ToolDecoration()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x010599ce
ToolFilling::~ToolFilling() {}

// FUNCTION: PURBLEPLACE 0x01059e3b
ToolFinalTouch::~ToolFinalTouch() {}

// FUNCTION: PURBLEPLACE 0x0105a386
ToolIcing::~ToolIcing() {}

// FUNCTION: PURBLEPLACE 0x0105afbc
ToolPan::~ToolPan()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0105c72f
FaceFeatureCheckBox::~FaceFeatureCheckBox()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01062937
ArcBehavior::~ArcBehavior()
{
    if (white)
    {
        white->DeleteAllChildren();
        white->DeleteSelf();
    }
    if (gold)
    {
        gold->DeleteAllChildren();
        gold->DeleteSelf();
    }
    if (sprite)
        sprite->DeleteSelf();
}

// FUNCTION: PURBLEPLACE 0x01062efd
Jar::~Jar()
{
    for (unsigned int i = 0; i < movies.count; ++i)
        delete movies.data[i];
    for (unsigned int i = 0; i < behaviors.count; ++i)
        delete behaviors.data[i];
}

// FUNCTION: PURBLEPLACE 0x01062fec
ProgressMeter::~ProgressMeter() {}

// FUNCTION: PURBLEPLACE 0x010655c0
PPSpriteDefinition::~PPSpriteDefinition()
{
    sprite->DeleteSelf();
}

// FUNCTION: PURBLEPLACE 0x01065c42
PPMovieInstance::~PPMovieInstance()
{
    for (unsigned int i = 0; i < frames.count; ++i)
    {
        delete FrameAt(i);
        frames.data[i] = 0;
    }
    frames.count = 0;
    node->DeleteSelf();
}

// FUNCTION: PURBLEPLACE 0x01066184
PurblePlaceMovie::~PurblePlaceMovie()
{
    for (unsigned int i = 0; i < instances.count; ++i)
    {
        instances.data[i]->node->Unpin();
        delete instances.data[i];
        instances.data[i] = 0;
    }
    instances.RemoveAll();
}

// FUNCTION: PURBLEPLACE 0x01066652
Sparks::~Sparks()
{
    if (white)
    {
        white->DeleteSelf();
        white = 0;
    }
    if (gold)
    {
        gold->DeleteSelf();
        gold = 0;
    }
    if (root)
    {
        root->DeleteSelf();
        root = 0;
    }
    target = 0;
}
