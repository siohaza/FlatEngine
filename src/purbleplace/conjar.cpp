#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01061fe7
void Jar::Init(Board* board)
{
    this->board = board;
    round = g_pConcentrationGame->round;
    exploding = 0;
}

// FUNCTION: PURBLEPLACE 0x01062008
void Jar::StopExplosion()
{
    if (!exploding)
        return;
    GameAudio::StopAllSounds();
    if (activeMovie)
    {
        activeMovie->SetPlaying(false);
        activeMovie->ResetAndHide();
    }
    if (board->settings->next && round->GetLevel() < board->layout->numLevels)
    {
        board->professor->DisplayLevel();
        board->NewLevel();
    }
    else
    {
        g_pConcentrationGame->SetState(2);
    }
}

// FUNCTION: PURBLEPLACE 0x01062078
void Jar::InitExplosion()
{
    if (exploding || !activeMovie)
        return;
    GameAudio::PlaySoundProto(0x6d, false, 0);
    board->introStopped = false;
    background->MoveToBack();
    exploding = 1;
    activeMovie->Show();
    activeMovie->SetPlaying(true);
}
// FUNCTION: PURBLEPLACE 0x010620c1
void Jar::HandleEvent(Event* event)
{
    if (event && event->type == Event::MouseDown && g_pConcentrationGame->tipManager)
        g_pConcentrationGame->tipManager->ShowJarTip();
}
// FUNCTION: PURBLEPLACE 0x010622b9
void Jar::LoadMovies()
{
    for (unsigned int i = 0; i < board->backs.count; ++i)
    {
        movieXml = g_pXmlManager->GetXml(board->backs.data[i]->moviePath);
        if (!movieXml)
            return;
        PurblePlaceMovie* movie = new PurblePlaceMovie();
        if (!movie->InitFromXml(movieXml, movieContainer, false))
        {
            delete movie;
            return;
        }
        movies.Add(movie);
        movie->SetPlaying(false);
        movie->SetLooping(false);
        movie->ResetAndHide();
    }
}
// FUNCTION: PURBLEPLACE 0x01062380
void Jar::Reset()
{
    exploding = 0;
    filledPoints = 0;
    const unsigned int level = round->GetLevel();
    activeMovie = level < movies.count ? movies.data[level] : 0;
}

static double PointAttribute(const XmlNode* point, const wchar_t* name)
{
    wchar_t* text = point->XPathAttributeSearchSingle(name);
    if (!text)
        return 0;
    const double value = wcstod(text, 0);
    delete[] text;
    return value;
}

// FUNCTION: PURBLEPLACE 0x010623a3
void Jar::DoFiller()
{
    static const wchar_t* const paths[] = {
        L"UI\\Concentration\\Shamrock_Points.xml", L"UI\\Concentration\\Heart_Points.xml",
        L"UI\\Concentration\\Smiley_Points.xml", L"UI\\Concentration\\GumDrop_Points.xml"};
    const unsigned int level = round->GetLevel();
    if (level >= 4 || level >= board->backs.count || !board->cards.count)
        return;
    points = g_pXmlManager->GetXml(paths[level]);
    if (!points)
        return;
    const unsigned int count = points->GetChildCount();
    const double limit = round->GetMatchCount() * (static_cast<double>(count) / board->cards.count);
    for (unsigned int i = filledPoints; i < count && i < limit; ++i)
    {
        const XmlNode* entry = points->GetChild(i);
        if (!entry || !entry->GetChildCount())
            continue;
        const XmlNode* point = entry->GetChild(0);
        NodeBase* node = NodeBase::Create(board->backs.data[level]->imagePath, fillerContainer);
        if (!node)
            return;
        node->SetScale(38);
        node->SetPosition(static_cast<int>(PointAttribute(point, L"/@x")),
                          static_cast<int>(PointAttribute(point, L"/@y")));
        node->SetRotation(static_cast<float>(PointAttribute(point, L"/@rotation") * 0.01745329238474369));
        fillers.Add(node);
    }
    filledPoints = static_cast<unsigned int>(limit);
}
// FUNCTION: PURBLEPLACE 0x010625c1
void ArcBehavior::Update(float deltaTime)
{
    (void)deltaTime;
    if (!sprite)
        return;
    ++frame;
    const double t = frame < jar->arcFrames ? static_cast<double>(frame) / jar->arcFrames : 1.0;
    const double start = (1.0 - t) * (1.0 - t);
    const double middle = 2.0 * (1.0 - t) * t;
    const double end = t * t;
    const POINT* path = points.data;
    const double x = path[0].x * start + path[1].x * middle + path[2].x * end;
    const double y = path[0].y * start + path[1].y * middle + path[2].y * end;
    const double scale = scales.data[0] * start + scales.data[1] * middle + scales.data[2] * end;
    sprite->SetPosition(static_cast<int>(x), static_cast<int>(y));
    sprite->SetRotation(sprite->rotation + 0.2f);
    sprite->SetScale(static_cast<unsigned int>(scale));
    if (frame > g_pConcentrationGame->uiLoader->GetArcFadeFrame())
    {
        if (white)
            white->SetAlpha(white->alpha - 1);
        if (gold)
            gold->SetAlpha(gold->alpha - 1);
        sprite->SetAlpha(sprite->alpha - 1);
    }
    if (frame >= jar->arcFrames)
    {
        sprite->SetVisible(false);
        if (white)
            white->SetVisible(false);
        if (gold)
            gold->SetVisible(false);
        jar->DoFiller();
    }
}

// FUNCTION: PURBLEPLACE 0x010627db
bool Jar::InitUI(NodeBase* parent)
{
    if (!g_pConcentrationGame->uiInitialized)
    {
        ConUILoader* loader = g_pConcentrationGame->uiLoader;
        container = loader->LoadJarContainer(parent);
        if (!container)
            return false;
        base = loader->LoadJarBase(container);
        background = loader->LoadJarBkg(container);
        movieContainer = loader->LoadJarMovieContainer(container);
        if (!base || !background || !movieContainer)
            return false;
        background->AddListener(this);
        LoadMovies();
        arcContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
        fillerContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
        foreground = loader->LoadJarFg(container);
        if (!arcContainer || !fillerContainer || !foreground)
            return false;
        arcContainer->SetName(L"ArcContainer");
        foreground->AddListener(this);
        arcFrames = loader->GetArcFrames();
        lidOffset = loader->GetLidOffset();
    }
    Reset();
    return activeMovie != 0;
}

// FUNCTION: PURBLEPLACE 0x010629a7
void ArcBehavior::Init(tagPOINT start, tagPOINT end, NodeBase* node, Jar* jar)
{
    this->jar = jar;
    const unsigned int level = jar->round->GetLevel();
    if (level >= jar->board->backs.count)
        return;
    sprite = static_cast<NodeSprite*>(NodeBase::Create(jar->board->backs.data[level]->imagePath, node));
    if (!sprite)
        return;
    sprite->SetRegistrationPoint(sprite->width / 2, sprite->height / 2);
    sprite->SetPosition(start.x, start.y);
    const int scale = jar->board->scale + 10;
    sprite->SetScale(scale);
    sprite->interactive = false;
    scales.Add(scale);
    scales.Add(scale * 2);
    scales.Add(scale / 2);

    gold = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\Concentration\\Emitter_gold.xml", sprite));
    white = static_cast<NodeEmitter*>(NodeBase::Create(L"UI\\Concentration\\Emitter_white.xml", sprite));
    NodeEmitter* emitters[] = {gold, white};
    for (int i = 0; i < 2; ++i)
    {
        NodeEmitter* emitter = emitters[i];
        if (!emitter)
            continue;
        emitter->onUpdate = ParticleUpdate;
        emitter->SetMaterial(1);
        emitter->localOrigin = false;
        emitter->SetPosition(-10, -10);
        emitter->SetVisible(true);
        emitter->setState(NodeEmitter::Running);
        emitter->onCreate = ParticlePaperCreation;
        emitter->interactive = false;
    }
    const LONG top = start.y < end.y ? start.y : end.y;
    POINT mid = {end.x + (start.x - end.x) / 2, top - arcHeight};
    points.Add(start);
    points.Add(mid);
    points.Add(end);
    frame = 0;
}
// FUNCTION: PURBLEPLACE 0x01062ba5
void Jar::DoFlyIntoJar(int x, int y)
{
    if (!container || !foreground || !arcContainer)
        return;
    POINT start = {x - container->x, y - container->y};
    POINT end = {static_cast<LONG>(foreground->height / 2), lidOffset + static_cast<LONG>(foreground->width / 2)};
    ArcBehavior* arc = new ArcBehavior();
    arc->arcHeight = y + 60;
    arc->Init(start, end, arcContainer, this);
    if (arc->sprite)
        behaviors.Add(arc);
    else
        delete arc;
}

// FUNCTION: PURBLEPLACE 0x01062c2c
void Jar::FreeUI()
{
    if (foreground)
        foreground->DeleteSelf();
    foreground = 0;
    CleanUpLevel();
    for (unsigned int i = 0; i < movies.count; ++i)
        delete movies.data[i];
    movies.RemoveAll();
    activeMovie = 0;
    if (movieContainer)
        movieContainer->DeleteSelf();
    if (container)
        container->DeleteSelf();
    container = arcContainer = movieContainer = fillerContainer = background = 0;
    base = 0;
}
// FUNCTION: PURBLEPLACE 0x01062cde
void Jar::CleanUpLevel()
{
    for (unsigned int i = 0; i < fillers.count; ++i)
        fillers.data[i]->DeleteSelf();
    fillers.RemoveAll();
    for (unsigned int i = 0; i < movies.count; ++i)
        movies.data[i]->ResetAndHide();
    for (unsigned int i = 0; i < behaviors.count; ++i)
        delete behaviors.data[i];
    behaviors.RemoveAll();
}

// FUNCTION: PURBLEPLACE 0x01062d4e
void Jar::Update(float deltaTime)
{
    if (!board || board->introDone != 1)
        return;
    for (unsigned int i = 0; i < behaviors.count;)
    {
        ArcBehavior* arc = behaviors.data[i];
        arc->Update(deltaTime);
        if (arc->frame >= arcFrames)
        {
            delete arc;
            behaviors.Remove(i);
        }
        else
        {
            ++i;
        }
    }
    const int state = g_pConcentrationGame->state;
    if (!behaviors.count && !exploding && board->CheckWinState() && state != 3 && state != 2 && state != 4)
        InitExplosion();

    if (!activeMovie || !exploding || !activeMovie->playing)
        return;
    if (board->introStopped)
    {
        StopExplosion();
        return;
    }
    activeMovie->Update(deltaTime);
    if (activeMovie->frameCount)
    {
        const double perFrame = (fillers.count + 2.0) / activeMovie->frameCount;
        const double threshold = fillers.count - 1.0 - activeMovie->GetCurrentFrame() * perFrame;
        for (unsigned int i = fillers.count; i && i - 1 >= threshold; --i)
            fillers.data[i - 1]->SetVisible(false);
    }
    if (!activeMovie->playing)
        StopExplosion();
}
