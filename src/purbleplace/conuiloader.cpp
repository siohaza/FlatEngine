#include "concentration.h"
#include "widgets.h"
#include "xmlnode.h"
#include "../runtime/oberlib/logging.h"

namespace ConUI
{
// GLOBAL: PURBLEPLACE 0x0100792c
extern const wchar_t loaderErrorFormat[] = L"%s() - %s";

// GLOBAL: PURBLEPLACE 0x0100846c
extern const wchar_t baseNodeType[] = L"Base";

// GLOBAL: PURBLEPLACE 0x0101f290
extern const wchar_t pathWidth[] = L"/Width";

// GLOBAL: PURBLEPLACE 0x01021a8c
extern const wchar_t pathSprite[] = L"/Sprite";

// GLOBAL: PURBLEPLACE 0x01022af8
extern const wchar_t concentrationFile[] = L"UI\\Concentration\\ConcentrationGame.xml";

// GLOBAL: PURBLEPLACE 0x0102400c
extern const wchar_t pathDesc[] = L"/Desc";

// GLOBAL: PURBLEPLACE 0x0102a708
extern const wchar_t pathScale[] = L"/scale";

// GLOBAL: PURBLEPLACE 0x0102a728
extern const wchar_t pathY[] = L"/y";

// GLOBAL: PURBLEPLACE 0x0102a730
extern const wchar_t pathX[] = L"/x";

// GLOBAL: PURBLEPLACE 0x0102de20
extern const wchar_t labelLoadJarFg[] = L"LoadJarFg()";

// GLOBAL: PURBLEPLACE 0x0102de54
extern const wchar_t labelLoadJarMovieContainer[] = L"LoadJarMovieContainer()";

// GLOBAL: PURBLEPLACE 0x0102de9c
extern const wchar_t labelLoadJarBkg[] = L"LoadJarBkg()";

// GLOBAL: PURBLEPLACE 0x0102deb8
extern const wchar_t labelLoadJarBase[] = L"LoadJarBase()";

// GLOBAL: PURBLEPLACE 0x0102ded4
extern const wchar_t labelLoadJarContainer[] = L"LoadJarContainer()";

// GLOBAL: PURBLEPLACE 0x0102dfb0
extern const wchar_t labelLoadProgressContainer[] = L"LoadProgressContainer()";

// GLOBAL: PURBLEPLACE 0x0102e044
extern const wchar_t labelLoadSneakPeekBackground[] = L"LoadSneakPeekBackground()";

// GLOBAL: PURBLEPLACE 0x0102e08c
extern const wchar_t labelLoadSneakPeekContainer[] = L"LoadSneakPeekContainer()";

// GLOBAL: PURBLEPLACE 0x0102e0dc
extern const wchar_t labelPeakArea[] = L"PeakArea";

// GLOBAL: PURBLEPLACE 0x0102e1d0
extern const wchar_t labelLoadTimeBarBkg[] = L"LoadTimeBarBkg()";

// GLOBAL: PURBLEPLACE 0x0102e210
extern const wchar_t labelLoadTimeBarContainer[] = L"LoadTimeBarContainer()";

// GLOBAL: PURBLEPLACE 0x010303b8
extern const wchar_t pathArcAnimation[] = L"/ArcAnimation";

// GLOBAL: PURBLEPLACE 0x010303d4
extern const wchar_t pathArcFrames[] = L"/Frames";

// GLOBAL: PURBLEPLACE 0x010303e4
extern const wchar_t pathLidOffSet[] = L"/LidOffSet";

// GLOBAL: PURBLEPLACE 0x010303fc
extern const wchar_t pathFadeFrame[] = L"/FadeFrame";

// GLOBAL: PURBLEPLACE 0x01030414
extern const wchar_t pathProgressMeterIndicators[] = L"/ProgressMeterIndicators";

// GLOBAL: PURBLEPLACE 0x01030448
extern const wchar_t pathYOffSet[] = L"/yOffSet";

// GLOBAL: PURBLEPLACE 0x0103045c
extern const wchar_t labelLoadBase[] = L"LoadBase()";

// GLOBAL: PURBLEPLACE 0x01030474
extern const char spriteError[] = "pTempSprite Container Failed";

// GLOBAL: PURBLEPLACE 0x01030494
extern const char baseContext[] = "ConUILoader::LoadBase()";

// GLOBAL: PURBLEPLACE 0x010304ac
extern const wchar_t missingXml[] = L"Xml didn't load";

// GLOBAL: PURBLEPLACE 0x010304cc
extern const wchar_t labelLoadSprite[] = L"LoadSprite()";

// GLOBAL: PURBLEPLACE 0x010304e8
extern const char spriteContext[] = "ConUILoader::LoadSprite()";

// GLOBAL: PURBLEPLACE 0x01030598
extern const wchar_t pathCards[] = L"/Cards";

// GLOBAL: PURBLEPLACE 0x0103070c
extern const wchar_t pathBoardSparks[] = L"/BoardSparks";

// GLOBAL: PURBLEPLACE 0x01030728
extern const wchar_t pathSparkFrames[] = L"/frames";

// GLOBAL: PURBLEPLACE 0x01030738
extern const wchar_t pathPlayArea[] = L"/PlayArea";

// GLOBAL: PURBLEPLACE 0x0103074c
extern const char containerError[] = "pTempBase Container Failed";

// GLOBAL: PURBLEPLACE 0x01030768
extern const wchar_t pathSneakPeekContainer[] = L"/SneakPeekContainer";

// GLOBAL: PURBLEPLACE 0x01030790
extern const wchar_t pathSneakPeekBackground[] = L"/SneakPeekBackground";

// GLOBAL: PURBLEPLACE 0x01030840
extern const wchar_t labelLoadSneakSparks[] = L"LoadSneakSparks()";

// GLOBAL: PURBLEPLACE 0x01030864
extern const wchar_t pathSneakSparks[] = L"/SneakSparks";

// GLOBAL: PURBLEPLACE 0x01030880
extern const wchar_t pathJarContainer[] = L"/JarContainer";

// GLOBAL: PURBLEPLACE 0x0103089c
extern const wchar_t labelJarBase[] = L"JarBase";

// GLOBAL: PURBLEPLACE 0x010308ac
extern const wchar_t pathJarBase[] = L"/JarBase";

// GLOBAL: PURBLEPLACE 0x010308c0
extern const wchar_t labelJarBkg[] = L"JarBkg";

// GLOBAL: PURBLEPLACE 0x010308d0
extern const wchar_t pathJarBkg[] = L"/JarBkg";

// GLOBAL: PURBLEPLACE 0x010308e0
extern const wchar_t labelCurJar[] = L"CurJar";

// GLOBAL: PURBLEPLACE 0x010308f0
extern const wchar_t pathJarFg[] = L"/JarFg";

// GLOBAL: PURBLEPLACE 0x01030900
extern const wchar_t pathJarMovieContainer[] = L"/JarMovieContainer";

// GLOBAL: PURBLEPLACE 0x01030928
extern const wchar_t pathTimeBarContainer[] = L"/TimeBarContainer";

// GLOBAL: PURBLEPLACE 0x0103094c
extern const wchar_t pathTimeBarGreen[] = L"/TimeBarGreen";

// GLOBAL: PURBLEPLACE 0x01030968
extern const wchar_t pathTimeBarBkg[] = L"/TimeBarBkg";

// GLOBAL: PURBLEPLACE 0x01030980
extern const wchar_t labelLoadTimeBarGreenSlice[] = L"LoadTimeBarGreenSlice()";

// GLOBAL: PURBLEPLACE 0x010309b0
extern const wchar_t labelLoadTimeBarRedlice[] = L"LoadTimeBarRedlice()";

// GLOBAL: PURBLEPLACE 0x010309dc
extern const wchar_t pathTimeBarRed[] = L"/TimeBarRed";

// GLOBAL: PURBLEPLACE 0x010309f4
extern const wchar_t pathProgressMeterContainer[] = L"/ProgressMeterContainer";

// GLOBAL: PURBLEPLACE 0x01030a24
extern const wchar_t labelLoadProfessorContainer[] = L"LoadProfessorContainer()";

// GLOBAL: PURBLEPLACE 0x01030a58
extern const wchar_t pathProfessorContainer[] = L"/ProfessorContainer";

// GLOBAL: PURBLEPLACE 0x01030504
extern const wchar_t labelLoadButton[] = L"LoadButton()";

// GLOBAL: PURBLEPLACE 0x01030520
extern const char buttonContext[] = "ConUILoader::LoadButton()";

// GLOBAL: PURBLEPLACE 0x0102e004
extern const wchar_t labelLoadToken[] = L"LoadSneakPeekToken()";

// GLOBAL: PURBLEPLACE 0x010307c0
extern const wchar_t tokenAccessName[] = L"|46364|CONSneakPeak|Sneak Peek Token";

// GLOBAL: PURBLEPLACE 0x0103080c
extern const wchar_t buttonName[] = L"Button";

// GLOBAL: PURBLEPLACE 0x0103081c
extern const wchar_t pathTokens[] = L"/SneakPeekTokens";

// GLOBAL: PURBLEPLACE 0x0103053c
extern const wchar_t animationError[] = L"Animation Failed";

// GLOBAL: PURBLEPLACE 0x01030560
extern const wchar_t labelLoadMovie[] = L"LoadMovie()";

// GLOBAL: PURBLEPLACE 0x01030578
extern const char movieXmlError[] = "pXml  Failed";

// GLOBAL: PURBLEPLACE 0x01030588
extern const wchar_t pathMovie[] = L"/Movie";

// GLOBAL: PURBLEPLACE 0x010305a8
extern const wchar_t pathProfessorEnter[] = L"/ProfessorEnterAnimation";

// GLOBAL: PURBLEPLACE 0x010305dc
extern const wchar_t pathProfessorLose[] = L"/ProfessorLoseAnimation";

// GLOBAL: PURBLEPLACE 0x0103060c
extern const wchar_t pathProfessorWin[] = L"/ProfessorWinAnimation";

// GLOBAL: PURBLEPLACE 0x0103063c
extern const wchar_t pathProfessorExit[] = L"/ProfessorExitAnimation";

// GLOBAL: PURBLEPLACE 0x0103066c
extern const wchar_t pathProfessorTalk[] = L"/ProfessorTalkAnimation";

// GLOBAL: PURBLEPLACE 0x0103069c
extern const wchar_t pathProfessorIdle[] = L"/ProfessorIdleAnimation";

// GLOBAL: PURBLEPLACE 0x010306cc
extern const wchar_t pathBonusTile[] = L"/BonusTileAnimation";

// GLOBAL: PURBLEPLACE 0x010306f4
extern const wchar_t pathSneakMovie[] = L"/SneakMovie";

}

using namespace ConUI;

// FUNCTION: PURBLEPLACE 0x01068d1a
ConUILoader::ConUILoader()
{
    root = g_pXmlManager->GetXml(concentrationFile);
}

ConUILoader::~ConUILoader() {}

// FUNCTION: PURBLEPLACE 0x01068d35
unsigned int ConUILoader::GetArcFrames()
{
    return root->XPathElementSearchSingle(pathArcAnimation)->GetXmlUInt(pathArcFrames, 0);
}

// FUNCTION: PURBLEPLACE 0x01068d50
unsigned int ConUILoader::GetLidOffset()
{
    return root->XPathElementSearchSingle(pathArcAnimation)->GetXmlUInt(pathLidOffSet, 0);
}

// FUNCTION: PURBLEPLACE 0x01068d6b
unsigned int ConUILoader::GetArcFadeFrame()
{
    return root->XPathElementSearchSingle(pathArcAnimation)->GetXmlUInt(pathFadeFrame, 0);
}

// FUNCTION: PURBLEPLACE 0x01068d86
NodeSprite* ConUILoader::CreateTimeSlice(NodeSprite* sprite, unsigned int index)
{
    sprite->SetPosition(sprite->x, index + sprite->y);
    sprite->animating = false;
    sprite->SetCurrentFrame(index);
    sprite->hitTestEnabled = true;
    sprite->interactive = false;
    return sprite;
}
// FUNCTION: PURBLEPLACE 0x01068dc0
unsigned int ConUILoader::GetProgressIndicatorYOffSet()
{
    return root->XPathElementSearchSingle(pathProgressMeterIndicators)->GetXmlUInt(pathYOffSet, 0);
}

// FUNCTION: PURBLEPLACE 0x01068ddb
NodeBase* ConUILoader::LoadBase(const XmlNode* description, NodeBase* parent)
{
    if (!description)
    {
        Log(0x40001u, loaderErrorFormat, baseContext, missingXml);
        return 0;
    }
    NodeBase* node = NodeBase::CreateFromType(baseNodeType, parent, true);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadBase, spriteError);
        return 0;
    }
    int x = description->GetXmlInt(pathX, 0);
    int y = description->GetXmlInt(pathY, 0);
    node->SetPosition(x, node->y);
    node->SetPosition(node->x, y);
    return node;
}

static __forceinline NodeBase* LoadGraphicNode(const XmlNode* description, NodeBase* parent, const char* context,
                                               const wchar_t* method)
{
    if (!description)
    {
        Log(0x40001u, loaderErrorFormat, context, missingXml);
        return 0;
    }
    wchar_t path[128];
    description->XPathElementSearchSingle(pathDesc)->GetXmlString(path, 128, pathSprite);
    NodeBase* sprite = NodeBase::Create(path, parent);
    if (!sprite)
    {
        Log(0x40001u, loaderErrorFormat, method, spriteError);
        return 0;
    }
    int x = description->GetXmlInt(pathX, 0);
    int y = description->GetXmlInt(pathY, 0);
    sprite->SetPosition(x, sprite->y);
    sprite->SetPosition(sprite->x, y);
    sprite->SetScale(description->GetXmlUInt(pathScale, 100));
    return sprite;
}

// FUNCTION: PURBLEPLACE 0x01068e7e
NodeSprite* ConUILoader::LoadSprite(const XmlNode* description, NodeBase* parent)
{
    return static_cast<NodeSprite*>(LoadGraphicNode(description, parent, spriteContext, labelLoadSprite));
}

// FUNCTION: PURBLEPLACE 0x01068f6e
NodeButton* ConUILoader::LoadButton(const XmlNode* description, NodeBase* parent)
{
    return static_cast<NodeButton*>(LoadGraphicNode(description, parent, buttonContext, labelLoadButton));
}

// FUNCTION: PURBLEPLACE 0x0106905e
PurblePlaceMovie* ConUILoader::LoadMovie(const XmlNode* animation, NodeBase* parent, bool pin)
{
    wchar_t path[128];
    const XmlNode* description = animation ? animation->XPathElementSearchSingle(pathDesc) : 0;
    if (!description || !description->GetXmlString(path, 128, pathMovie))
        return 0;
    const XmlNode* xml = g_pXmlManager->GetXml(path);
    if (!xml)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadMovie, movieXmlError);
        return 0;
    }
    PurblePlaceMovie* movie = new PurblePlaceMovie;
    if (!movie->InitFromXml(xml, parent, pin))
    {
        Log(0x8000000u, animationError);
        delete movie;
        return 0;
    }
    movie->SetPlaying(false);
    movie->SetLooping(false);
    movie->ResetAndHide();
    return movie;
}

// FUNCTION: PURBLEPLACE 0x01069137
unsigned int ConUILoader::GetCardWidth()
{
    return root->XPathElementSearchSingle(pathCards)->GetXmlUInt(pathWidth, -1);
}

// FUNCTION: PURBLEPLACE 0x01069152
PurblePlaceMovie* ConUILoader::LoadProfessorEnter(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorEnter), parent, true);
}

// FUNCTION: PURBLEPLACE 0x01069178
PurblePlaceMovie* ConUILoader::LoadProfessorLose(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorLose), parent, true);
}

// FUNCTION: PURBLEPLACE 0x0106919e
PurblePlaceMovie* ConUILoader::LoadProfessorWin(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorWin), parent, true);
}

// FUNCTION: PURBLEPLACE 0x010691c4
PurblePlaceMovie* ConUILoader::LoadProfessorExit(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorExit), parent, true);
}

// FUNCTION: PURBLEPLACE 0x010691ea
PurblePlaceMovie* ConUILoader::LoadProfessorTalk(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorTalk), parent, true);
}

// FUNCTION: PURBLEPLACE 0x01069210
PurblePlaceMovie* ConUILoader::LoadProfessorIdle(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathProfessorIdle), parent, true);
}

// FUNCTION: PURBLEPLACE 0x01069236
PurblePlaceMovie* ConUILoader::LoadBonusTile(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathBonusTile), parent, true);
}

// FUNCTION: PURBLEPLACE 0x0106925c
PurblePlaceMovie* ConUILoader::LoadSneakMovie(NodeBase* parent)
{
    return LoadMovie(root->XPathElementSearchSingle(pathSneakMovie), parent, true);
}

// FUNCTION: PURBLEPLACE 0x01069282
unsigned int ConUILoader::GetBoardSparkFrames()
{
    return root->XPathElementSearchSingle(pathBoardSparks)->GetXmlUInt(pathSparkFrames, 15);
}

// FUNCTION: PURBLEPLACE 0x0106929d
NodeSprite* ConUILoader::LoadPlayArea(NodeBase* parent)
{
    return LoadSprite(root->XPathElementSearchSingle(pathPlayArea), parent);
}

// FUNCTION: PURBLEPLACE 0x010692c1
NodeBase* ConUILoader::LoadSneakPeekContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathSneakPeekContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadSneakPeekContainer, containerError);
        return 0;
    }
    node->tabStop = true;
    return node;
}

// FUNCTION: PURBLEPLACE 0x0106930d
NodeSprite* ConUILoader::LoadSneakPeekBackground(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathSneakPeekBackground), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadSneakPeekBackground, spriteError);
        return 0;
    }
    node->hitTestEnabled = true;
    node->SetName(labelPeakArea);
    return node;
}

// FUNCTION: PURBLEPLACE 0x01069369
NodeButton* ConUILoader::LoadSneakPeekToken(NodeBase* parent, int index)
{
    NodeButton* button = LoadButton(root->XPathElementSearchSingle(pathTokens)->GetChild(index), parent);
    if (!button)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadToken, spriteError);
        return 0;
    }
    button->SetName(buttonName);
    button->handlesDirectionalFocus = true;
    button->tabStop = true;
    button->SetAccessName(tokenAccessName);
    return button;
}

// FUNCTION: PURBLEPLACE 0x010693df
NodeSprite* ConUILoader::LoadSneakSparks(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathSneakSparks), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadSneakSparks, spriteError);
        return 0;
    }
    node->SetVisible(false);
    return node;
}

// FUNCTION: PURBLEPLACE 0x01069434
NodeBase* ConUILoader::LoadJarContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathJarContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadJarContainer, spriteError);
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x0106947a
NodeSprite* ConUILoader::LoadJarBase(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathJarBase), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadJarBase, spriteError);
        return 0;
    }
    node->SetName(labelJarBase);
    return node;
}

// FUNCTION: PURBLEPLACE 0x010694d2
NodeSprite* ConUILoader::LoadJarBkg(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathJarBkg), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadJarBkg, spriteError);
        return 0;
    }
    node->SetName(labelJarBkg);
    node->hitTestEnabled = true;
    return node;
}

// FUNCTION: PURBLEPLACE 0x0106952e
NodeSprite* ConUILoader::LoadJarFg(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathJarFg), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadJarFg, spriteError);
        return 0;
    }
    node->hitTestEnabled = true;
    node->animating = false;
    node->SetVisible(true);
    node->SetName(labelCurJar);
    return node;
}

// FUNCTION: PURBLEPLACE 0x0106959a
NodeBase* ConUILoader::LoadJarMovieContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathJarMovieContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadJarMovieContainer, spriteError);
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x010695e0
NodeBase* ConUILoader::LoadTimeBarContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathTimeBarContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadTimeBarContainer, spriteError);
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x01069626
unsigned int ConUILoader::GetTimeBarFrames(NodeBase* container)
{
    NodeSprite* sprite = LoadSprite(root->XPathElementSearchSingle(pathTimeBarGreen), container);
    unsigned int count = sprite->GetCurrentMaxFrames();
    if (sprite)
        sprite->DeleteSelf();
    return count;
}

// FUNCTION: PURBLEPLACE 0x01069664
NodeSprite* ConUILoader::LoadTimeBarBkg(NodeBase* parent)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathTimeBarBkg), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadTimeBarBkg, spriteError);
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x010696aa
NodeSprite* ConUILoader::LoadTimeBarGreenSlice(NodeBase* parent, unsigned int index)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathTimeBarGreen), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadTimeBarGreenSlice, spriteError);
        return 0;
    }
    return CreateTimeSlice(node, index);
}

// FUNCTION: PURBLEPLACE 0x010696fd
NodeSprite* ConUILoader::LoadTimeBarRedSlice(NodeBase* parent, unsigned int index)
{
    NodeSprite* node = LoadSprite(root->XPathElementSearchSingle(pathTimeBarRed), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadTimeBarRedlice, spriteError);
        return 0;
    }
    node->SetVisible(false);
    return CreateTimeSlice(node, index);
}

// FUNCTION: PURBLEPLACE 0x0106975d
NodeBase* ConUILoader::LoadProgressContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathProgressMeterContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadProgressContainer, spriteError);
        return 0;
    }
    return node;
}

// FUNCTION: PURBLEPLACE 0x010697a3
NodeBase* ConUILoader::LoadProfessorContainer(NodeBase* parent)
{
    NodeBase* node = LoadBase(root->XPathElementSearchSingle(pathProfessorContainer), parent);
    if (!node)
    {
        Log(0x40001u, loaderErrorFormat, labelLoadProfessorContainer, spriteError);
        return 0;
    }
    return node;
}
