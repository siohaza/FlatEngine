#include "xmlnode.h"
#include "tips.h"
#include "concentrationui.h"
#include <stdlib.h>
#include <wchar.h>
#include <windows.h>

struct PPMovieFrame;
struct TrackedXml;
class PPMovieInstance;
class PPSpriteDefinition;
class IEventListener;
class NodeBase;
class Card;
class ButtonTool;
class FaceFeatureSprite;
class HistorySlotWidget;
class Access_Node;
class Layer;
class Str;
class NodeButton;
class Cake;

template class Array<XmlNode*>;
template class Array<PPMovieFrame*>;
class Tool;
class Particle;
template class Array<Particle*>;
template class Array<TrackedXml*>;
template class Array<PPMovieInstance*>;
template class Array<PPSpriteDefinition*>;
template class Array<IEventListener*>;
template class Array<NodeBase*>;
template class Array<Card*>;
template class Array<Cake*>;
template class Array<PurbleChef::PendingShow*>;
template class Array<CCTipManager::QueuedTip*>;
template class Array<BAPTipManager::QueuedTip*>;
template class Array<ButtonTool*>;
template class Array<FaceFeatureSprite*>;
template class Array<int>;
template class Array<unsigned int>;
template class Array<unsigned char>;
template class SortedListW<XmlNode::XmlString*>;
template class SortedListW<TipManager::TipInfo*>;
template class SortedListW<FaceFeatureSprite*>;
template class SortedListW<unsigned int>;
template class SortedListW<void*>;
template class SortedListW<TweakVars::Binding*>;
template class Array<HistorySlotWidget*>;
template class Array<Access_Node*>;
template class Array<Layer*>;
template class Array<Tool*>;
template class Array<NodeButton*>;
template class Array<Str*>;
bool operator!=(const tagPOINT& a, const tagPOINT& b)
{
    return a.x != b.x || a.y != b.y;
}
