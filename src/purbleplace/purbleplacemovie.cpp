#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0106560f
bool PurblePlaceMovie::SetPlaying(bool playing)
{
    if (initialized)
    {
        this->playing = playing;
        return true;
    }
    return false;
}

// FUNCTION: PURBLEPLACE 0x0106562a
bool PurblePlaceMovie::SetLooping(bool looping)
{
    if (initialized)
    {
        this->looping = looping;
        return true;
    }
    return false;
}

// FUNCTION: PURBLEPLACE 0x01065645
void PurblePlaceMovie::SetListener(IEventListener* listener)
{
    this->listener = listener;
}

// FUNCTION: PURBLEPLACE 0x010656b8
bool PPMovieInstance::IsFrameActive(unsigned int id)
{
    for (unsigned int i = 0; i < frames.count; ++i)
    {
        if (FrameAt(i)->id == id)
            return 1;
    }
    return 0;
}

// FUNCTION: PURBLEPLACE 0x010656e6
bool PPMovieInstance::InitFromXml(const XmlNode* instance, NodeSprite* sprite)
{
    node = sprite->Copy();
    if (!node)
        return false;
    node->SetULRegistration(true);

    unsigned int count = 0;
    const XmlNode** elements = instance->XPathElementSearch(L"/Frame", &count);
    if (!elements || !count)
    {
        delete[] elements;
        return false;
    }

    for (unsigned int i = 0; i < count; ++i)
    {
        const XmlNode* element = elements[i];
        wchar_t* number = element->XPathAttributeSearchSingle(L"/@num");
        if (!number)
        {
            delete[] elements;
            return false;
        }
        wchar_t* xScale = element->XPathAttributeSearchSingle(L"/@xscale");
        wchar_t* yScale = element->XPathAttributeSearchSingle(L"/@yscale");
        wchar_t* x = element->XPathAttributeSearchSingle(L"/@x");
        wchar_t* y = element->XPathAttributeSearchSingle(L"/@y");
        wchar_t* rotation = element->XPathAttributeSearchSingle(L"/@rotation");
        wchar_t* alpha = element->XPathAttributeSearchSingle(L"/@alpha");

        PPMovieFrame* frame = new PPMovieFrame();
        frame->id = wcstoul(number, 0, 0);
        if (x)
        {
            frame->x = wcstoul(x, 0, 0);
            frame->flags |= PPMovieFrame::X;
        }
        if (y)
        {
            frame->y = wcstoul(y, 0, 0);
            frame->flags |= PPMovieFrame::Y;
        }
        if (xScale)
        {
            frame->xScale = wcstoul(xScale, 0, 0);
            frame->flags |= PPMovieFrame::XScale;
        }
        if (yScale)
        {
            frame->yScale = wcstoul(yScale, 0, 0);
            frame->flags |= PPMovieFrame::YScale;
        }
        if (rotation)
        {
            int degrees = static_cast<int>(wcstoul(rotation, 0, 0));
            frame->rotation = degrees * 0.017453292f;
            frame->flags |= PPMovieFrame::Rotation;
        }
        if (alpha)
        {

            frame->alpha = static_cast<unsigned __int64>(wcstoul(alpha, 0, 0) * static_cast<double>(2.55f));
            frame->flags |= PPMovieFrame::Alpha;
        }
        frames.Add(reinterpret_cast<XmlNode*>(frame));
        delete[] number;
        delete[] xScale;
        delete[] yScale;
        delete[] x;
        delete[] y;
        delete[] rotation;
        delete[] alpha;
    }
    delete[] elements;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0106591b
void PPMovieInstance::UpdateFrame(unsigned int frame)
{
    unsigned int count = frames.count;
    PPMovieFrame* found = 0;
    unsigned int index = 0;
    if (count)
    {
        while (!found)
        {
            PPMovieFrame* candidate = FrameAt(index);
            if (candidate->id == frame)
                found = candidate;
            if (++index >= count)
            {
                if (!found)
                    return;
                break;
            }
        }
        if (found->flags & PPMovieFrame::X)
            node->SetPosition(found->x, node->y);
        if (found->flags & PPMovieFrame::Y)
            node->SetPosition(node->x, found->y);
        if (found->flags & PPMovieFrame::XScale)
            node->SetXScale(found->xScale);
        if (found->flags & PPMovieFrame::YScale)
            node->SetYScale(found->yScale);
        if (found->flags & PPMovieFrame::Rotation)
            node->SetRotation(found->rotation);
        if (found->flags & PPMovieFrame::Alpha)
            node->SetAlpha(found->alpha);
    }
}

__forceinline void PurblePlaceMovie::NotifyComplete()
{
    if (listener)
    {
        Event* event = Event::CreateGameEvent(Event::MovieComplete);
        if (event)
        {
            static_cast<Event_MovieComplete*>(event)->movie = this;
            listener->HandleEvent(event);
            event->Delete();
        }
    }
}

__forceinline void PurblePlaceMovie::ApplyFrames()
{
    for (unsigned int frame = currentFrame; frame <= position; ++frame)
    {
        for (unsigned int i = 0; i < instances.count; ++i)
            instances.data[i]->UpdateFrame(frame);
    }
    currentFrame = static_cast<unsigned int>(_floorf(position));
}

// FUNCTION: PURBLEPLACE 0x010659eb
void PurblePlaceMovie::Update(float deltaTime)
{
    if (!playing || !initialized || !frameCount)
        return;

    position += deltaTime * 30.0f * speed / 30.0f;
    if (position >= frameCount)
    {
        NotifyComplete();
        if (looping)
            position = static_cast<unsigned int>(_floorf(position)) % frameCount;
        else
        {
            position = frameCount - 1;
            playing = false;
        }
    }
    ApplyFrames();
}

// FUNCTION: PURBLEPLACE 0x01065b0f
void PurblePlaceMovie::CompleteMovie(bool suppressEvent)
{
    position = frameCount - 1;
    playing = false;
    ApplyFrames();
    if (!suppressEvent)
        NotifyComplete();
}

// FUNCTION: PURBLEPLACE 0x01065bd2
void PurblePlaceMovie::ResetAndHide()
{
    position = 0.0f;
    currentFrame = 0;
    for (unsigned int i = 0; i < instances.count; ++i)
    {
        instances.data[i]->UpdateFrame(0);
        instances.data[i]->node->SetVisible(false);
    }
}

// FUNCTION: PURBLEPLACE 0x01065c0b
void PurblePlaceMovie::Show()
{
    for (unsigned int i = 0; i < instances.count; ++i)
    {
        PPMovieInstance* instance = instances.data[i];
        instance->node->SetVisible(true);
    }
}

class MovieDefinitions
{
  public:
    ~MovieDefinitions()
    {
        for (unsigned int i = 0; i < items.count; ++i)
            delete items.data[i];
    }

    NodeSprite* Find(const Str& name) const
    {
        for (unsigned int i = 0; i < items.count; ++i)
            if (items.data[i]->Equals(name))
                return items.data[i]->sprite;
        return 0;
    }

    Array<PPSpriteDefinition*> items;
};

// FUNCTION: PURBLEPLACE 0x01065c31
unsigned int PurblePlaceMovie::GetCurrentFrame()
{
    return static_cast<unsigned int>(_floorf(position));
}

// FUNCTION: PURBLEPLACE 0x01065cae
bool PurblePlaceMovie::InitFromXml(const XmlNode* movie, NodeBase* parent, bool pin)
{
    MovieDefinitions definitions;
    unsigned int count = 0;
    const XmlNode** images = movie->XPathElementSearch(L"/Animations/Images/ImageDef", &count);
    if (!images)
        return false;
    for (unsigned int i = 0; i < count; ++i)
    {
        wchar_t* name = images[i]->XPathAttributeSearchSingle(L"/@name");
        wchar_t* path = images[i]->XPathAttributeSearchSingle(L"/@xml");
        NodeBase* image = name && path ? NodeBase::Create(path, parent) : 0;
        delete path;
        if (!image || !image->InheritsFrom(SpriteNode))
        {
            if (image)
                image->DeleteSelf();
            delete name;
            delete images;
            return false;
        }
        NodeSprite* sprite = static_cast<NodeSprite*>(image);
        if (pin)
            sprite->Pin();
        definitions.items.Add(new PPSpriteDefinition(name, sprite));
        delete name;
    }
    delete images;

    wchar_t* length = movie->XPathAttributeSearchSingle(L"/Animations/Library/@frameCount");
    if (!length)
        return false;
    frameCount = wcstoul(length, 0, 0);
    delete length;
    wchar_t* fps = movie->XPathAttributeSearchSingle(L"/Animations/Library/@FPS");
    speed = fps ? static_cast<float>(wcstod(fps, 0)) : 30.0f;
    delete fps;

    const XmlNode** layers = movie->XPathElementSearch(L"/Animations/Library/ImageInstance", &count);
    if (!layers)
        return false;
    for (unsigned int i = 0; i < count; ++i)
    {
        wchar_t* name = layers[i]->XPathAttributeSearchSingle(L"/@name");
        NodeSprite* sprite = name ? definitions.Find(name) : 0;
        delete name;
        if (!sprite)
        {
            delete layers;
            return false;
        }
        PPMovieInstance* instance = new PPMovieInstance;
        if (!instance->InitFromXml(layers[i], sprite))
        {
            delete instance;
            delete layers;
            return false;
        }
        instances.Add(instance);
    }
    delete layers;
    initialized = true;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0106612a
bool PurblePlaceMovie::SetFrame(unsigned int frame)
{
    if (!playing)
        return false;
    if (frame > frameCount)
        return false;
    currentFrame = static_cast<unsigned int>(_floorf(position));
    position = static_cast<float>(frame);
    Update(0.0f);
    return true;
}
