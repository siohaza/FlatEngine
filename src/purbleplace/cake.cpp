#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01040bb5
__declspec(noinline) void Cake::AnimateLeft()
{
    container->SetAnimationTime(animationLeft, 0.0f);
    container->ResumeAnimation(animationLeft);
    Log(0x1000000u, L"Cake::AnimateLeft()");
}

// FUNCTION: PURBLEPLACE 0x01040be7
__declspec(noinline) void Cake::AnimateRight()
{
    container->SetAnimationTime(animationRight, 0.0f);
    container->ResumeAnimation(animationRight);
    Log(0x1000000u, L"Cake::AnimateRight()");
}

// FUNCTION: PURBLEPLACE 0x01040c19
__declspec(noinline) void Cake::AnimateDownLeft()
{
    container->ResumeAnimation(animationDownLeft);
    Log(0x1000000u, L"Cake::AnimateDownLeft()");
}

// FUNCTION: PURBLEPLACE 0x01040c36
__declspec(noinline) void Cake::AnimateUpRight()
{
    container->ResumeAnimation(animationUpRight);
    Log(0x1000000u, L"Cake::AnimateUpRight()");
}

// FUNCTION: PURBLEPLACE 0x01040c53
void Cake::SetXPos(int x)
{
    container->SetPosition(x, container->y);
    container->Update(0.0f);
}

// FUNCTION: PURBLEPLACE 0x01040c7b
void Cake::SetYPos(int y)
{
    container->SetPosition(container->x, y);
    container->Update(0.0f);
}

// FUNCTION: PURBLEPLACE 0x01040ca3
void Cake::SetWaxPaperVisibility(bool visible)
{
    waxPaper->SetVisible(visible);
}

// FUNCTION: PURBLEPLACE 0x01040cb1
void Cake::OnAnimEnd(Event_AnimationComplete* event)
{
    if (event->animationId == animationLeft)
        Log(0x1000000u, L"Cake::OnAnimEnd(): SlideLeftAnim");
    if (event->animationId == animationRight)
        Log(0x1000000u, L"Cake::OnAnimEnd(): SlideRightAnim");
    if (event->animationId == animationDownLeft)
        Log(0x1000000u, L"Cake::OnAnimEnd(): SlideDownLeftAnim");
    if (event->animationId == animationUpRight)
        Log(0x1000000u, L"Cake::OnAnimEnd(): SlideUpRightAnim ");
    if (event->animationId == moveToBox)
        Log(0x1000000u, L"Cake::OnAnimEnd(): MoveToBoxAnim");
    if (event->animationId == moveToTrash)
        Log(0x1000000u, L"Cake::OnAnimEnd(): MoveToTrashAnim");
    int animation = event->animationId;
    if (animation == animationLeft || animation == animationUpRight)
        g_pComfyCakesGame->conveyor->OnEndSlideLeft();
    else if (animation == animationRight || animation == animationDownLeft)
        g_pComfyCakesGame->conveyor->OnEndSlideRight();
    int finalAnim = event->animationId;
    if (finalAnim == moveToBox || finalAnim == moveToTrash)
        g_pComfyCakesGame->OnEndAnimateToTrash(this);
}

// FUNCTION: PURBLEPLACE 0x01040da8
Cake::Cake()
{
    container = 0;
    waxPaper = 0;
    animationRight = 0;
    animationLeft = 0;
    animationDownLeft = 0;
    animationUpRight = 0;
    moveToTrash = 0;
    moveToBox = 0;
    layerHeight = 0;
    orderHighlighted = false;
}

// FUNCTION: PURBLEPLACE 0x01040df2
__declspec(noinline) int Cake::Compare(Cake* other)
{
    Log(0x1000000u, L"Cake::Compare()::pOtherCake == %u", other);
    if (!other)
        return 5;
    int selfDecorations[4] = {-1, -1, -1, -1};
    int otherDecorations[4] = {-1, -1, -1, -1};
    unsigned int selfCount = layerArray.count;
    unsigned int otherCount = other->layerArray.count;
    bool pendingDecorations = false;
    unsigned int common = selfCount < otherCount ? selfCount : otherCount;
    for (unsigned int i = 0; i < common; ++i)
    {
        Layer* selfLayer = layerArray.data[i];
        Layer* otherLayer = other->layerArray.data[i];
        int station = selfLayer->station;
        int type = selfLayer->type;
        int otherType = otherLayer->type;
        int shape = selfLayer->shape;
        int otherShape = otherLayer->shape;
        if (station == 2)
        {
            if (static_cast<unsigned int>(type - 6) > 3 || otherType < 6 || otherType > 9 || otherLayer->station != 2)
                return 5;
            selfDecorations[type - 6] = selfLayer->orientation;
            pendingDecorations = true;
            otherDecorations[otherType - 6] = otherLayer->orientation;
            continue;
        }
        if (pendingDecorations)
        {
            pendingDecorations = false;
            for (int j = 0; j < 4; ++j)
            {
                if (selfDecorations[j] != otherDecorations[j])
                {
                    if (selfDecorations[j] != -1 && otherDecorations[j] != -1)
                        return 1;
                    return 5;
                }
                selfDecorations[j] = -1;
                otherDecorations[j] = -1;
            }
        }
        if (i == 0 && common == 1 && shape == otherShape)
            return 3;
        if (type != otherType || shape != otherShape || (type == 13 && selfLayer->flavor != otherLayer->flavor))
            return 5;
        if (station == 0 || station == 3 || station == 4 || station == 5)
        {
            if (shape == 4)
            {
                if (selfLayer->orientation % 2 != otherLayer->orientation % 2)
                    return 2;
            }
            else if (shape == 5)
            {
                if (selfLayer->orientation != otherLayer->orientation)
                    return 2;
            }
        }
    }
    if (pendingDecorations)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (selfDecorations[j] != otherDecorations[j])
            {
                if (selfDecorations[j] != -1 && otherDecorations[j] != -1)
                    return 1;
                return 5;
            }
            selfDecorations[j] = -1;
            otherDecorations[j] = -1;
        }
    }
    if (otherCount > selfCount)
        return 3;
    return otherCount < selfCount ? 4 : 0;
}

// FUNCTION: PURBLEPLACE 0x01041043
bool Cake::CanRemoveAndAddLayer(unsigned int station, unsigned int type)
{
    if (layerArray.count)
    {
        const unsigned int currentStation = layerArray.data[layerArray.count - 1]->station;
        const unsigned int currentType = layerArray.data[layerArray.count - 1]->type;
        int operation = LayerOperations::GetLayerOperation(currentStation, station);
        if (operation == 6 && currentType == type)
            return false;
        return operation == 6;
    }
    return false;
}

// FUNCTION: PURBLEPLACE 0x0104108f
bool Cake::CanAddLayer(unsigned int station, unsigned int type)
{
    Log(0x1000000u, L"Cake::CanAddLayer()::uiStation == %u", station);
    Log(0x1000000u, L"Cake::CanAddLayer()::uiType == %u", type);
    CCTipManager* tip = g_pComfyCakesGame->tipManager;
    const int paperWidth = waxPaper->width;
    const unsigned int count = layerArray.count;
    int currentStation = 0;
    if (!count)
    {
        if (station != 1)
        {
            if (g_pPurblePlaceManager->settings->showTips)
            {
                switch (station)
                {
                case 0:
                    tip->ShowSimpleTip(waxPaper, L"IllegalMoveBatterOnEmpty", 0, paperWidth, false);
                    break;
                case 2:
                    tip->ShowSimpleTip(waxPaper, L"IllegalMoveDecorationsOnPanOrEmpty", 0, paperWidth, false);
                    break;
                case 3:
                    tip->ShowSimpleTip(waxPaper, L"IllegalMoveFillingOnPanOrEmpty", 0, paperWidth, false);
                    break;
                case 4:
                    tip->ShowSimpleTip(waxPaper,
                                       type == 13 ? L"IllegalMoveGlazeOnPanOrEmpty" : L"IllegalMoveSugarOnPanOrEmpty",
                                       0, paperWidth, false);
                    break;
                case 5:
                    tip->ShowSimpleTip(waxPaper, L"IllegalMoveIcingOnPanOrEmpty", 0, paperWidth, false);
                    break;
                }
            }
            return false;
        }
    }
    else
    {
        currentStation = layerArray.data[count - 1]->station;
        int operation = LayerOperations::GetLayerOperation(currentStation, station);
        if (!operation)
        {
            if (g_pPurblePlaceManager->settings->showTips)
            {
                switch (station)
                {
                case 0:
                    if (currentStation == 0)
                        tip->ShowSimpleTip(waxPaper, L"IllegalMoveBatterOnBatter", 0, paperWidth, false);
                    break;
                case 2:
                    if (currentStation == 1)
                        tip->ShowSimpleTip(waxPaper, L"IllegalMoveDecorationsOnPanOrEmpty", 0, paperWidth, false);
                    break;
                case 3:
                    if (currentStation == 1)
                        tip->ShowSimpleTip(waxPaper, L"IllegalMoveFillingOnPanOrEmpty", 0, paperWidth, false);
                    break;
                case 4:
                    if (currentStation == 1)
                        tip->ShowSimpleTip(
                            waxPaper, type == 13 ? L"IllegalMoveGlazeOnPanOrEmpty" : L"IllegalMoveSugarOnPanOrEmpty", 0,
                            paperWidth, false);
                    break;
                case 5:
                    if (currentStation == 1)
                        tip->ShowSimpleTip(waxPaper, L"IllegalMoveIcingOnPanOrEmpty", 0, paperWidth, false);
                    break;
                }
            }
            return false;
        }
        if (operation == 6)
            return false;
    }
    if (station == 1)
    {
        unsigned int batterLayers = 0;
        for (unsigned int i = 0; i < count; ++i)
            if (layerArray.data[i]->station == 0)
                ++batterLayers;
        return batterLayers < 3;
    }
    if (station == 2)
    {
        for (int i = layerArray.count - 1; i >= 0; --i)
            if (layerArray.data[i]->station == 0)
                return true;
        return false;
    }
    if (type == 13)
    {
        for (int i = layerArray.count - 1; i >= 0; --i)
        {
            Layer* layer = layerArray.data[i];
            if (layer->station == 0)
                break;
            if (layer->station == 5 || layer->type == 13)
                return true;
        }
        if (g_pPurblePlaceManager->settings->showTips)
            tip->ShowSimpleTip(waxPaper, L"IllegalMoveGlazeNoIcing", 0, paperWidth, false);
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010412da
__declspec(noinline) bool Cake::DeleteTopLayer()
{
    if (layerArray.count > 0)
    {
        layerHeight -= layerArray.data[layerArray.count - 1]->heightDelta;
        delete layerArray.data[layerArray.count - 1];
        layerArray.data[layerArray.count - 1] = 0;
        if (layerArray.count > 0)
            --layerArray.count;
        return true;
    }
    return false;
}

// FUNCTION: PURBLEPLACE 0x0104132b
void Cake::StartFadeOutAnimation()
{
    for (unsigned int i = 0; i < layerArray.count; ++i)
        layerArray.data[i]->StartFadeOutAnimation();
}

// FUNCTION: PURBLEPLACE 0x0104134c
void Cake::SetVisible(bool visible)
{
    for (unsigned int i = 0; i < layerArray.count; ++i)
        layerArray.data[i]->node->SetVisible(visible);
}

// FUNCTION: PURBLEPLACE 0x01041379
Layer* Cake::GetLayer(unsigned int index)
{
    if (layerArray.count && index < layerArray.count)
        return layerArray.data[index];
    return 0;
}

// FUNCTION: PURBLEPLACE 0x0104139a
__declspec(noinline) Layer* Cake::GetTopLayer()
{
    if (layerArray.count > 0)
        return layerArray.data[layerArray.count - 1];
    return 0;
}

// FUNCTION: PURBLEPLACE 0x010413ac
void Cake::HandleEvent(Event* event)
{
    if (event && event->type == Event::AnimationComplete)
        OnAnimEnd(static_cast<Event_AnimationComplete*>(event));
}

// FUNCTION: PURBLEPLACE 0x010413c8
void Cake::SetLayerOrientation(unsigned int index, int orientation)
{
    layerArray.data[index]->SetOrientation(orientation, 0, 0, 0, 0);
}

// FUNCTION: PURBLEPLACE 0x010413e8
bool Cake::ToXml(XmlNode* node)
{
    Log(0x1000000u, L"Cake::ToXml)");
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"Cake");
    if (!root)
    {
        Log(0x1000000u, L"Cake::ToXml() - Failed to create the root node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, L"X", container->x))
    {
        Log(0u, L"Layer::ToXml() - Failed to append the x position node.");
        return false;
    }
    if (!SerializableData::AppendInt(root, L"Y", container->y))
    {
        Log(0u, L"Layer::ToXml() - Failed to append the y position node.");
        return false;
    }
    XmlNode* layersNode = SerializableData::AppendEmptyNode(root, L"Layers");
    if (!layersNode)
    {
        Log(0x1000000u, L"Cake::ToXml() - Failed to create the layers node.");
        return false;
    }
    for (unsigned int i = 0; i < layerArray.count; ++i)
    {
        Layer* layer = layerArray.data[i];
        if (!layer->ToXml(layersNode))
        {
            Log(0x1000000u, L"Cake::ToXml() - Failed to serialize a layer.");
            return false;
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x010414ab
void Cake::Cleanup()
{
    unsigned int count = layerArray.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        delete layerArray.data[i];
        layerArray.data[i] = 0;
    }
    layerArray.count = 0;
    layerArray.FreeExtra();
    moveToBox = 0;
    moveToTrash = 0;
    animationRight = 0;
    animationLeft = 0;
    if (waxPaper)
    {
        waxPaper->DeleteSelf();
        waxPaper = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x01041528
bool Cake::PutLayerOnTop(int station, int layerType, int shape, int orientation)
{
    const XmlNode* layerXml =
        g_pComfyCakesGame->GetLayerXML(static_cast<unsigned int>(layerType), static_cast<unsigned int>(shape));
    if (!layerXml)
    {
        Log(0x400001u, L"Cake::PutLayerOnTop() - Couldn't get the layer xml node.");
        return false;
    }
    Layer* layer = new Layer();
    if (!layer->InitLayer(layerXml, container))
    {
        Log(0x400001u, L"Cake::PutLayerOnTop() - Failed to initialize a layer.");
        if (layer)
            delete layer;
        return false;
    }
    layer->node->SetPosition(layer->node->x, layerHeight);
    layer->node->Update(0.0f);
    (layer->node)->SetFPS(0);
    layer->height = layerHeight;
    layerHeight += layer->heightDelta;
    layer->station = station;
    layer->type = layerType;
    if (station == 1)
        layer->shape = layerType;
    else
        layer->shape = shape;
    SetLayerOrientation(layerArray.Add(layer), orientation);
    layer->node->Update(0.0f);
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104166d
unsigned int Cake::AttachAnimation(const wchar_t* source)
{
    if (!source)
        return 0;
    unsigned int length = 0;
    while (source[length])
        ++length;
    unsigned int state = ResourceAnimation::Create(source, length + 1);
    if (!state)
    {
        Log(0x400001u, L"Cake::AttachAnimation() - Failed to load the animation: %s.", source);
        Cleanup();
        return 0;
    }
    unsigned int result = container->AddAnimation(state, false);
    if (result)
        container->StopAnimation(result);
    return result;
}

// FUNCTION: PURBLEPLACE 0x010416de
bool Cake::AddLayer(unsigned int station, unsigned int type)
{
    Log(0x1000000u, L"Cake::AddLayer()::uiStation == %u", station);
    Log(0x1000000u, L"Cake::AddLayer()::uiType == %u", type);
    unsigned int shape;
    int operation;
    if (layerArray.count)
    {
        Layer* top = layerArray.data[layerArray.count - 1];
        operation = LayerOperations::GetLayerOperation(static_cast<unsigned int>(top->station), station);
        shape = static_cast<unsigned int>(top->shape);
    }
    else
    {
        operation = 1;
        if (station != 1)
        {
            Log(0x1000000u, L"Cake::AddLayer() - Tried to add a non-pan layer to an empty platter.");
            return false;
        }
        shape = type;
    }
    int orientation = 0;
    if (station != 2 && station != 1)
    {
        int index = static_cast<int>(layerArray.count) - 1;
        Layer* layer = layerArray.data[index];
        while (layer->station != 1)
        {
            if (layer->station == 0 || index == 0)
                break;
            --index;
            layer = layerArray.data[index];
        }
        orientation = layerArray.data[index]->orientation;
    }
    if (!operation)
        return false;
    switch (operation)
    {
    case 1:
        if (!PutLayerOnTop(static_cast<int>(station), static_cast<int>(type), static_cast<int>(shape), orientation))
        {
            Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
            return false;
        }
        return true;
    case 2:
    {
        unsigned int index = layerArray.count;
        Layer* layer = layerArray.data[index - 1];
        layerHeight -= layer->heightDelta;
        delete layer;
        layerArray.data[index - 1] = 0;
        layerArray.Remove(index - 1);
        if (!PutLayerOnTop(static_cast<int>(station), static_cast<int>(type), static_cast<int>(shape), orientation))
        {
            Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
            return false;
        }
        return true;
    }
    case 3:
    {
        unsigned int index = layerArray.count;
        while (layerArray.data[index - 1]->station != 0)
        {
            Layer* layer = layerArray.data[index - 1];
            layerHeight -= layer->heightDelta;
            delete layer;
            layerArray.data[index - 1] = 0;
            --index;
            layerArray.Remove(index);
        }
        if (!PutLayerOnTop(static_cast<int>(station), static_cast<int>(type), static_cast<int>(shape), orientation))
        {
            Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
            return false;
        }
        return true;
    }
    case 4:
    {
        unsigned int index = layerArray.count;
        while (true)
        {
            --index;
            Layer* layer = layerArray.data[index];
            if (!layer->station)
                break;
            if (layer->station == 2)
            {
                layerHeight -= layer->heightDelta;
                delete layer;
                layerArray.Remove(index);
            }
        }
        if (!PutLayerOnTop(static_cast<int>(station), static_cast<int>(type), static_cast<int>(shape), orientation))
        {
            Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
            return false;
        }
        layerArray.data[layerArray.count - 1]->orientation = orientation;
        return true;
    }
    case 5:
        if (type == 13)
        {
            int index = static_cast<int>(layerArray.count) - 1;
            Layer* layer = layerArray.data[index];
            if (!layer->station)
                return true;
            while (layer->station != 0)
            {
                if (layer->station == 5)
                {
                    const XmlNode* glazeXml = g_pComfyCakesGame->GetGlazeXML(static_cast<unsigned int>(layer->type),
                                                                             static_cast<unsigned int>(layer->shape));
                    if (!glazeXml)
                    {
                        Log(0x400001u, L"Cake::AddLayer() - Couldn't get the layer xml node.");
                        return false;
                    }
                    Layer* newLayer = new Layer();
                    if (!newLayer->InitLayer(glazeXml, container))
                    {
                        Log(0x400001u, L"Cake::AddLayer() - Failed to initialize a layer.");
                        if (newLayer)
                            delete newLayer;
                        return false;
                    }
                    newLayer->node->SetPosition(newLayer->node->x, layer->node->y);
                    newLayer->node->Update(0.0f);
                    newLayer->node->SetFPS(0);
                    newLayer->station = static_cast<int>(station);
                    newLayer->type = 13;
                    newLayer->flavor = layer->type;
                    newLayer->height = layer->height;
                    newLayer->shape = layer->shape;
                    newLayer->SetOrientation(orientation, 0, 0, 0, 0);
                    newLayer->node->Update(0.0f);
                    delete layer;
                    layerArray.Remove(static_cast<unsigned int>(index));
                    layerArray.Insert(static_cast<unsigned int>(index), newLayer);
                    for (unsigned int i = static_cast<unsigned int>(index); i < layerArray.count; ++i)
                        layerArray.data[i]->node->MoveToFront();
                }
                --index;
                layer = layerArray.data[index];
                if (!layer->station)
                    return true;
            }
        }
        else if (type == 14)
        {
            int index = static_cast<int>(layerArray.count) - 1;
            while (layerArray.data[index]->station != 0)
            {
                Layer* layer = layerArray.data[index];
                if (layer->type == 14)
                {
                    layerHeight -= layer->heightDelta;
                    delete layer;
                    layerArray.data[index] = 0;
                    layerArray.Remove(static_cast<unsigned int>(index));
                }
                --index;
            }
            unsigned int savedStation = 0;
            unsigned int savedType = 0;
            unsigned int savedShape = 0;
            int savedOrientation = 0;
            bool hadDecoration = false;
            if (layerArray.count)
            {
                Layer* top = layerArray.data[layerArray.count - 1];
                if (top->station == 2)
                {
                    savedStation = static_cast<unsigned int>(top->station);
                    savedType = static_cast<unsigned int>(top->type);
                    savedShape = static_cast<unsigned int>(top->shape);
                    savedOrientation = top->orientation;
                    hadDecoration = true;
                    DeleteTopLayer();
                }
            }
            if (!PutLayerOnTop(static_cast<int>(station), 14, static_cast<int>(shape), orientation))
            {
                Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
                return false;
            }
            if (!hadDecoration)
                return true;
            if (!PutLayerOnTop(static_cast<int>(savedStation), static_cast<int>(savedType),
                               static_cast<int>(savedShape), savedOrientation))
            {
                Log(0x400001u, L"Cake::AddLayer() - Failed to readd the decoration layer on top.");
                return false;
            }
            return true;
        }
        return true;
    case 6:
        if (!PutLayerOnTop(static_cast<int>(station), static_cast<int>(type), static_cast<int>(shape), orientation))
        {
            Log(0x400001u, L"Cake::AddLayer() - Failed to put a layer on top.");
            return false;
        }
        return true;
    default:
        return true;
    }
}
// FUNCTION: PURBLEPLACE 0x01041b34
bool Cake::FromXml(const XmlNode* node)
{
    SetXPos(node->GetXmlInt(L"/X", -1));
    SetYPos(node->GetXmlInt(L"/Y", -1));
    XmlNode* layersRoot = const_cast<XmlNode*>(node->XPathElementSearchSingle(L"/Layers"));
    if (!layersRoot)
    {
        Log(0x400001u, L"Cake::FromXml() - Failed to get the layer list root for the cake.");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** layerNodes = layersRoot->XPathElementSearch(L"/Layer", &count);
    for (unsigned int i = 0; i < count; ++i)
    {
        const XmlNode* layer = layerNodes[i];
        unsigned int station = layer->GetXmlUInt(L"/Station", 0xffffffff);
        unsigned int type = layer->GetXmlUInt(L"/Type", 0xffffffff);
        int orientation = layer->GetXmlInt(L"/Orientation", -1);
        if (!station)
        {
            unsigned int shape = layer->GetXmlUInt(L"/Shape", 0xffffffff);
            if (!AddLayer(1, shape))
            {
                Log(0x400001u, L"Cake::FromString() - Failed to add the pan layer.");
                delete[] layerNodes;
                return false;
            }
        }
        if (type == 13)
        {
            unsigned int flavor = layer->GetXmlUInt(L"/Flavor", 0xffffffff);
            if (!AddLayer(5, flavor))
            {
                Log(0x400001u, L"Cake::FromString() - Failed to add the glaze layer.");
                delete[] layerNodes;
                return false;
            }
        }
        if (!AddLayer(station, type))
        {
            Log(0x400001u, L"Cake::FromString() - Failed to add the cake layer.");
            delete[] layerNodes;
            return false;
        }
        SetLayerOrientation(i, orientation);
    }
    delete[] layerNodes;
    return true;
}

// FUNCTION: PURBLEPLACE 0x01041cb0
bool Cake::Init(NodeBase* parent)
{
    Log(0x1000000u, L"Cake::Init()::pParent == %u", parent);
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x400001u, L"Cake::Init() - Failed to create the cake container.");
        Cleanup();
        return false;
    }
    container->AddListener(static_cast<IEventListener*>(this));
    waxPaper = NodeBase::Create(L"UI\\ComfyCakes\\WaxPaperSprite.xml", container);
    if (!waxPaper)
    {
        Log(0x400001u, L"Cake::Init() - Failed to create the cake sprite.");
        Cleanup();
        return false;
    }
    waxPaper->SetAccessible(true, 0x28u);
    waxPaper->SetAccessName(LocalizeMessage(L"|42631|CCCake|Wax Paper"));
    waxPaper->SetMaterial(1u);
    (static_cast<NodeSprite*>(waxPaper))->SetClipping(true);
    animationLeft = AttachAnimation(L"UI\\ComfyCakes\\CakeSlideLeftAnim.xml");
    if (!animationLeft)
    {
        Log(0x400001u, L"Cake::Init() - Couldn't load the cake slide left anim.");
        Cleanup();
        return false;
    }
    animationRight = AttachAnimation(L"UI\\ComfyCakes\\CakeSlideRightAnim.xml");
    if (!animationRight)
    {
        Log(0x400001u, L"Cake::Init() - Couldn't load the cake slide right anim.");
        Cleanup();
        return false;
    }
    animationDownLeft = AttachAnimation(L"UI\\ComfyCakes\\CakeSlideDownLeftAnim.xml");
    if (!animationDownLeft)
    {
        Log(0x400001u, L"%s - %s", L"Cake::Init()", L"Failed to create the slide down left animation.");
        Cleanup();
        return false;
    }
    animationUpRight = AttachAnimation(L"UI\\ComfyCakes\\CakeSlideUpRightAnim.xml");
    if (!animationUpRight)
    {
        Log(0x400001u, L"%s - %s", L"Cake::Init()", L"Failed to create the slide up right animation.");
        Cleanup();
        return false;
    }
    moveToTrash = AttachAnimation(L"UI\\ComfyCakes\\CakeMoveToTrashAnim.xml");
    if (!moveToTrash)
    {
        Log(0x400001u, L"Cake::Init() - Failed to load the cake to trash anim.");
        Cleanup();
        return false;
    }
    moveToBox = AttachAnimation(L"UI\\ComfyCakes\\CakeMoveToBoxAnim.xml");
    if (!moveToBox)
    {
        Log(0x400001u, L"Cake::Init() - Failed to load the cake to box anim.");
        Cleanup();
        return false;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01049a7c
__declspec(noinline) NodeBase* Cake::GetContainer()
{
    return container;
}
