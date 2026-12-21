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

// FUNCTION: PURBLEPLACE 0x0103edc1
BuildAPurbleGame::BuildAPurbleGame()
    : difficultySettings(new BAPGeneralData()), gameSettings(new BAPRoundData()), constants(new BAPConstants()),
      initXml(0), controlHeld(false), statsLoaded(false), uiInitialized(false), curtainActive(false), started(false),
      inputRegistered(false), showStartTip(false), uiParent(0), background(0), forcedTemplateId(-1), winContainer(0),
      winMovie(0), guessButton(0), curtainRod(0), curtain(0), spotlight(0), spotlight2(0), featureSet(0),
      curtainNode(0), colorCount(0), guessHistory(0), stage(0), winFace(0), face(0), guessCountLabel(0), lockNode(0),
      newGameButton(0), exitGameButton(0), newGameLabel(0), exitGameLabel(0), frameDelta(0.0f), timerEvent(0),
      tipManager(new BAPTipManager())
{
    state = 5;
    showStartTip = true;
    for (int i = 0; i < 5; ++i)
        featureResults[i] = false;
}

// FUNCTION: PURBLEPLACE 0x01040a90
ButtonTool::ButtonTool()
{
    toolType = -1;
    button = 0;
    tool = 0;
}

// FUNCTION: PURBLEPLACE 0x010420d1
CakeScreen::CakeScreen()
{
    cakeX = 0;
    cakeY = 0;
    container = 0;
    background = 0;
    display = 0;
    cake = 0;
    glass = 0;
    highlightNode = 0;
    highlightAnimation = 0;
    displayAnimation = 0;
}

// FUNCTION: PURBLEPLACE 0x01043264
ColorCountWidget::ColorCountWidget()
{
    exactAnimation = 0;
    colorAnimation = 0;
    container = 0;
    simpleSprite = 0;
    simpleLabel = 0;
    exactSprite = 0;
    colorSprite = 0;
    exactLabel = 0;
    colorLabel = 0;
    exactCount = 0;
    colorCount = 0;
    animating = false;
}

// FUNCTION: PURBLEPLACE 0x01045c3b
ComfyCakesGame::ComfyCakesGame()
{
    toolsLayoutActive = true;
    finishedCountDirty = true;
    missedCountDirty = true;
    roundTimerDirty = true;
    gameStartTipPending = true;
    firstWinMessagePending = true;
    generalData = 0;
    stats = 0;
    for (int i = 0; i < 3; ++i)
        difficultySettings[i] = 0;
    tweakVars = 0;
    settingsLoaded = false;
    inputRegistered = false;
    timeAttackMode = false;
    slideTime = 0.0f;
    generalDataLoaded = false;
    locked = false;
    focusWrapUsed = false;
    firstFillingShown = false;
    matchedOrderShown = false;
    uiInitialized = false;
    deliveryInProgress = false;
    startTipPending = true;
    timerAnimation = 0;
    rightBeltAnimation = 0;
    shippingSignDeliveryAnimation = 0;
    shippingSignNoDeliveryAnimation = 0;
    conveyorPlatformAnimation = 0;
    cakeBoxAnimation = 0;
    trashCanAnimation = 0;
    droppingBoxAnimation = 0;
    gameXml = 0;
    layerXml = 0;
    glazeXml = 0;
    decorationXml = 0;
    backgroundColor = static_cast<unsigned int>(-481610);
    background = 0;
    cakeScreen = 0;
    chef = 0;
    trashCan = 0;
    cakeBox = 0;
    shippingSignBackground = 0;
    shippingSign = 0;
    redLight = 0;
    rightBelt = 0;
    conveyorPlatform = 0;
    droppingBox = 0;
    conveyor = 0;
    leftButton = 0;
    rightButton = 0;
    focusDefault = 0;
    nextHistorySlot = 0;
    gameRoot = 0;
    slideLeftNode = 0;
    slideRightNode = 0;
    timerNode1 = 0;
    timerNode2 = 0;
    focusNode1 = 0;
    focusNode2 = 0;
    extraNode1 = 0;
    extraNode2 = 0;
    state = 4;
    tipManager = new CCTipManager();
}

// FUNCTION: PURBLEPLACE 0x01049c6e
ConveyorBelt::ConveyorBelt()
{
    container = 0;
    leftContainer = 0;
    mainContainer = 0;
    leftSprite = 0;
    wall = 0;
    animationID = 0;
    slideCount = 0;
    beltLocked = 0;
    pendingCake = 0;
}

// FUNCTION: PURBLEPLACE 0x0104afe1
Curtain::Curtain()
    : rootNode(0), closingSprite(0), headContainer(0), openAnimation(0), closeAnimation(0), introAnimation(0),
      shortIntroAnimation(0), questionAnimation(0), questionCloseAnimation(0), activeAnimations(0), configNode(0),
      state(Closed)
{
    for (int i = 0; i < 3; ++i)
    {
        panels[i] = 0;
        panelAnimations[i] = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x0104f3c9
Face::Face() : container(0), head(0), body(0), scale(100), inflateAnimation(0), winAnimationCount(0)
{
    for (int i = 0; i < 5; ++i)
    {
        icons[i] = 0;
        featureColors[i] = -1;
        randomFeatureColors[i] = -1;
    }
}

// FUNCTION: PURBLEPLACE 0x0104fc6d
FaceFeature::FaceFeature(unsigned int featureType, unsigned int color, unsigned int version)
{
    this->featureType = featureType;
    this->color = color;
    this->version = version;
}

// FUNCTION: PURBLEPLACE 0x010503b5
FaceFeatureButton::FaceFeatureButton()
{
    node = 0;
    feature = 0;
    button = 0;
    checkBox = 0;
    fadeInAnimation = 0;
    fadeOutAnimation = 0;
    enabled = locked = ghosted = false;
    hasWinAnimation = false;
}

// FUNCTION: PURBLEPLACE 0x01050794
FaceFeatureSprite::FaceFeatureSprite()
{
    face = 0;
    node = 0;
    icon = 0;
    animation = 0;
    framed1 = 0;
    framed2 = 0;
    name = 0;
}

// FUNCTION: PURBLEPLACE 0x01050a6d
FramedAnimation::FramedAnimation() throw()
{
    owner = 0;
    node = 0;
    animation1 = 0;
    soundId = 0;
    animation2 = 0;
    counter = 0;
}

// FUNCTION: PURBLEPLACE 0x0105181c
FeatureSet::FeatureSet()
{
    counts[0] = 0;
    counts[1] = 0;
    returnFocus = 0;
    container = 0;
    SetShelfFeatureRange(0);
    for (int i = 0; i < 5; ++i)
    {
        debugColor[i] = -1;
        debugVersion[i] = -1;
        selected[i] = 0;
    }
    for (int i = 0; i < 125; ++i)
        buttons[i] = 0;
    for (int i = 0; i < 25; ++i)
        featureVersions[i] = 0;
    for (int i = 0; i < 15; ++i)
        shelves[i] = 0;
    for (int i = 0; i < 3; ++i)
        colorIndicators[i] = 0;
}

// FUNCTION: PURBLEPLACE 0x0105283a
GuessButton::GuessButton()
{
    idleDelay = 10.0f;
    button = 0;
    graphic = 0;
    animation = 0;
    timerEvent = 0;
}

// FUNCTION: PURBLEPLACE 0x01052b7d
HistoryWindow::HistoryWindow()
{
    firstVisibleGuess = 0;
    previousButton = 0;
    nextButton = 0;
    container = 0;
}

// FUNCTION: PURBLEPLACE 0x01053c4a
Layer::Layer()
{
    station = 0;
    type = 0;
    flavor = 0;
    orientation = 0;
    height = 0;
    heightDelta = 0;
    shape = 0;
    fadeAnimation = 0;
    node = 0;
}

// FUNCTION: PURBLEPLACE 0x01054000
PurbleChef::PurbleChef()
    : lastUpdate(0), pendingState(Hidden), pendingTime(0), pendingStop(false), idleTimeLimit(0), enterMovie(0),
      leaveMovie(0), idleMovie(0), talkMovie(0), winMovie(0), loseMovie(0), overlayNode(0)
{
    state = Hidden;
}

// FUNCTION: PURBLEPLACE 0x010573ed
Shelf::Shelf() : graphic(0), itemsY(0), first(16), second(16), itemList(0) {}

// FUNCTION: PURBLEPLACE 0x01057e7d
Stage::Stage()
    : container(0), figure(0), head(0), body(0), inflate(0), headAnimation(0), bodyAnimation(0), animationCount(0)
{
    for (int i = 0; i < 3; ++i)
    {
        twinkles[i] = 0;
        twinkleAnimations[i] = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x010582dc
Tool::Tool()
    : node(0), machine(0), station(0), beltPosition(0), busy(false), phase(Idle), auxiliaryNode(0), previousType(0),
      selectedType(0), shakeAnimation(0), highlight(0), highlightAnimation(0)
{
}

// FUNCTION: PURBLEPLACE 0x01058ac6
ToolBatter::ToolBatter()
    : pendingType(0), actionSprite(0), fallingSprite(0), fallingAnimation(0), activeFillSprite(0),
      activeFillAnimation(0), fallingBaseY(0)
{
    selectedType = 0;
    for (int i = 0; i < 3; ++i)
    {
        fillSprites[i] = 0;
        fillAnims[i] = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x010594dd
ToolDecoration::ToolDecoration()
    : actionSprite(0), fallingSprite(0), timerEvent(0), fallStep(0.0f), maxY(0), fallingAnimation(0)
{
}

// FUNCTION: PURBLEPLACE 0x01059993
ToolFilling::ToolFilling() : baseSprite(0), actionSprite(0), splatSprite(0), actionAnimation(0), splatAnimation(0) {}

// FUNCTION: PURBLEPLACE 0x01059de7
ToolFinalTouch::ToolFinalTouch() : actionSprite(0), baseSprite(0), actionX(0), actionY(0)
{
    previousType = 13;
    selectedType = 13;
}

// FUNCTION: PURBLEPLACE 0x0105a33c
ToolIcing::ToolIcing()
    : actionSprite(0), streamSprite(0), splatSprite(0), splatY(0), streamAnimation(0), splatAnimation(0)
{
    previousType = 15;
    selectedType = 15;
}

// FUNCTION: PURBLEPLACE 0x0105aa04
ToolPan::ToolPan()
    : pendingType(0), dispenser(0), pan(0), timerEvent(0), velocity(0), startY(0), endY(0), releaseX(0),
      dispenseAnimation(0), panAnimation(0)
{
}

// FUNCTION: PURBLEPLACE 0x0105c708
FaceFeatureCheckBox::FaceFeatureCheckBox()
{
    owner = 0;
    container = 0;
    control = 0;
    checkmark = 0;
    cross = 0;
    highlight = 0;
    highlightAnimation = 0;
    state = 1;
}

// FUNCTION: PURBLEPLACE 0x01062259
Jar::Jar()
    : container(0), arcContainer(0), movieContainer(0), fillerContainer(0), base(0), activeMovie(0), foreground(0),
      board(0), background(0), points(0), round(0), movieXml(0), filledPoints(0), arcFrames(0), lidOffset(0),
      exploding(0)
{
}

// FUNCTION: PURBLEPLACE 0x01062594
ArcBehavior::ArcBehavior() : white(0), gold(0), frame(0), jar(0), arcHeight(0), sprite(0) {}

// FUNCTION: PURBLEPLACE 0x01062fcc
ProgressMeter::ProgressMeter() : buttons(16)
{
    round = 0;
    container = 0;
    showingFinal = false;
}

// FUNCTION: PURBLEPLACE 0x010655a3
PPSpriteDefinition::PPSpriteDefinition(const wchar_t* name, NodeSprite* sprite) : Str(name)
{
    this->sprite = sprite;
}

// FUNCTION: PURBLEPLACE 0x010656a4
PPMovieInstance::PPMovieInstance() : frames(16), node(0) {}

// FUNCTION: PURBLEPLACE 0x010659c1
PurblePlaceMovie::PurblePlaceMovie()
{
    position = 0.0f;
    currentFrame = 0;
    frameCount = 0;
    looping = false;
    initialized = false;
    listener = 0;
    playing = true;
}

// FUNCTION: PURBLEPLACE 0x010682cf
Level::Level() : numCardTypes(0), totalTime(0), next(0), levelIndex(0)
{
    cardPairs[0] = 0;
}

// FUNCTION: PURBLEPLACE 0x01068374
CardBacks::CardBacks() {}

// FUNCTION: PURBLEPLACE 0x01068377
Difficulty::Difficulty()
    : numCols(0), numRows(0), xSpacing(0), ySpacing(0), numTricky(0), numTrickier(0), numLevels(0), difficultyIndex(0),
      levels(new Level()), numStartTokens(0)
{
}

__declspec(noinline) HistorySlotWidget::HistorySlotWidget()
{
    node00 = 0;
    node04 = 0;
    first = 0;
    second = 0;
    face = 0;
}
