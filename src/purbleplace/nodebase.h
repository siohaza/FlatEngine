#pragma once

#include "containers.h"
#include "state.h"

class IEventListener;
class Event;
struct IDirect3DTexture9;
struct SheetTexture;
class Material;
class ButtonTool;
class AnimationState;
class XmlNode;
class NodeBase;
class NodeSprite;
class NodeLabel;
class NodeButton;
class Tip;
class MenuScene;

enum NodeType
{
    BaseNode = 0,
    SpriteNode = 1,
    ButtonNode = 2,
    LabelNode = 3,
    EmitterNode = 4,
    ShotNode = 5
};

class Tip : public IEventListener
{
  public:
    struct TipSource
    {
        NodeBase* parent;
        const wchar_t* stylePath;
        wchar_t* title;
        wchar_t* message;
        int minWidth;
        int minHeight;
        int maxWidth;
        int maxHeight;
        int imageWidth;
        int imageHeight;
        NodeSprite* sprite;
    };

    explicit Tip(NodeBase* owner);
    virtual ~Tip();
    virtual void HandleEvent(Event* event);
    bool Initialize(const TipSource* source, bool pinResources);
    void Arrange();
    void Show();
    void Close(bool animate);
    void SetRolloverDisabled();
    unsigned int GetHeight() const;

  protected:
    void OnTipFadedOut();

  private:
    void TickFade();

    NodeBase* owner;
    NodeBase* container;
    NodeSprite* back;
    NodeSprite* leftBorder;
    NodeSprite* rightBorder;
    NodeSprite* topBorder;
    NodeSprite* bottomBorder;
    NodeSprite* ulCorner;
    NodeSprite* urCorner;
    NodeSprite* llCorner;
    NodeSprite* lrCorner;
    NodeLabel* titleLabel;
    NodeLabel* bodyLabel;
    NodeSprite* infoSprite;
    NodeButton* closeButton;
    NodeSprite* customSprite;
    unsigned int width;
    unsigned int height;
    unsigned int titleOffsetX;
    unsigned int titleOffsetY;
    unsigned int bodyOffsetX;
    unsigned int bodyOffsetY;
    unsigned int closeButtonOffsetX;
    unsigned int closeButtonOffsetY;
    int imageWidth;
    int imageHeight;
    int minWidth;
    int minHeight;
    int maxWidth;
    int maxHeight;
    int fadeAlpha;
    unsigned int timerEvent;
    bool rolloverDisabled;
};

// VTABLE: PURBLEPLACE 0x01030f44
class NodeBase
{
  public:
    friend class UserInterface;
    friend class MenuScene;
    bool InheritsFrom(NodeType type);
    static NodeBase* __stdcall CreateFromType(const wchar_t* type, NodeBase* parent, bool directCreate);
    static NodeBase* __stdcall Create(const wchar_t* path, NodeBase* parent);
    NodeBase* GetChild(unsigned int index);
    virtual void Update(float deltaTime);
    virtual void UpdateZero();
    virtual void HandleEvent(Event* event);
    virtual void HandleEventRecursive(Event* event);
    virtual const wchar_t* GetAccessDefaultAction() const;
    unsigned int GetTabIndex() const;
    virtual const wchar_t* GetAccessDescription() const;
    virtual const wchar_t* GetAccessKeyShortcut() const;
    virtual const wchar_t* GetAccessName() const;
    unsigned int GetAccessRole() const;
    virtual unsigned int GetAccessState();
    virtual const wchar_t* GetAccessValue() const;
    void GetLayoutLocation(int* x, int* y) const;
    void GetLayoutSize(unsigned int* w, unsigned int* h) const;
    const wchar_t* GetName() const;
    void GetOverriddenBoundingBox(int& x, int& y, unsigned int& w, unsigned int& h) const;
    void SetOverriddenBoundingBox(int x, int y, unsigned int w, unsigned int h);
    bool IsDescendentOf(NodeBase* ancestor) const;
    void SetAccessRole(unsigned int role);
    void SetAccessible(bool accessible, unsigned int role);
    void SetPosition(int x, int y);
    void ImportNode(NodeBase* node);
    void SetRotation(float angle);
    void SetSize(unsigned int w, unsigned int h);
    void SetScale(unsigned int value);
    void SetXScale(unsigned int value);
    void SetYScale(unsigned int value);
    void SetVisible(bool value);
    bool TreeVisible();
    void SetAccessDefaultAction(const wchar_t* text);
    void SetAccessDescription(const wchar_t* text);
    void SetAccessKeyShortcut(const wchar_t* text);
    void SetAccessName(const wchar_t* text);
    void SetAccessValue(const wchar_t* text);
    void SetName(const wchar_t* text);
    void SetMaterial(unsigned int materialClass);
    void SetMaterial(const Material* material);
    void AddListener(IEventListener* listener);
    void RemoveListener(IEventListener* listener);
    void RemoveAllListeners();
    int GetMyChildIndex();
    void SortSiblings(int(__cdecl* compare)(const void*, const void*));
    void MoveToBack();
    void MoveToFront();
    virtual NodeBase* HitTest(int x, int y, bool includeHidden);
    virtual void Render(unsigned int layer);

  protected:
    NodeBase();
    virtual ~NodeBase();
    virtual bool Load(const XmlNode* xml);
    static NodeBase* __stdcall CreateFromXmlNode(const XmlNode* node, NodeBase* parent);
    static NodeBase* CreateNodeByType(const wchar_t* type);
    static void FinishNodeCreation(NodeBase* node, NodeBase* parent);
    NodeBase* HitTestChildren(int x, int y);
    void UpdateCurrentPositions();
    void RenderChildren(unsigned int layer);
    void UpdateChildren(float deltaTime);

  public:
    void DeleteAllChildren();
    void DeleteChild(NodeBase* child);
    void DeleteSelf();
    void SetAnimationTime(unsigned int animation, float time);
    void SetAnimationTimeToEnd(unsigned int animation);
    void SetAnimationReverse(unsigned int animation, bool reverse);
    void ResumeAnimation(unsigned int animation);
    void StopAnimation(unsigned int animation);
    void CompleteAnimation(unsigned int animation, bool unused);
    void RemoveAllAnimations();
    unsigned int AddAnimation(unsigned int animation, bool unused);
    bool IsAnimationPlaying(unsigned int animation) const;
    const AnimationState* GetAnimationState(unsigned int animation) const;
    bool ShowTip(const Tip::TipSource* source, bool pin);
    void HideTip(bool animate);
    void DestroyTip();
    void SetTipRolloverDisabled();

    int x;
    int y;
    int width;
    unsigned int height;
    unsigned int scale;
    unsigned int xScale;
    unsigned int yScale;
    float rotation;
    bool topLevel;
    bool visible;
    bool boundsOverridden;
    bool useOriginalBoundsForHitTest;
    int boxX;
    int boxY;
    unsigned int boxWidth;
    unsigned int boxHeight;
    unsigned int renderLayer;
    bool hitTestEnabled;
    unsigned int renderHandle;
    bool interactive;
    bool handlesDirectionalFocus;
    bool tabStop;
    Array<NodeBase*> children;
    Array<unsigned int> types;
    wchar_t* name;
    NodeBase* parent;
    bool accessible;
    wchar_t* accessDefaultAction;
    wchar_t* accessDescription;
    wchar_t* accessKeyShortcut;
    wchar_t* accessName;
    wchar_t* accessValue;
    unsigned int accessRole;
    bool selected;
    bool selectable;
    unsigned char m_paddingAfterSelectable[2];
    Array<IEventListener*> listeners;
    unsigned int tabIndex;
    Tip* tip;
    friend class Tip;
    int left;
    int top;
    int right;
    int bottom;
    float layoutRotation;
    unsigned int materialClass;
    void* animationContext;
#ifndef _WIN64
#endif
};

// VTABLE: PURBLEPLACE 0x01032ea8
class NodeSprite : public NodeBase
{
  public:
    struct Animation
    {
        struct Texture
        {
            wchar_t* path;
            unsigned int references;
            unsigned int pins;
            bool depthSensitive;
            SheetTexture* sheet;
            ~Texture();
        };

        Texture* texture;
        unsigned int sheetX, sheetY;
        unsigned int frameCount;
        unsigned int framesPerRow;
        bool filtered;
        unsigned int offsetX, offsetY;
    };

    unsigned int GetCurrentMaxFrames() const;
    void SetFPS(unsigned int fps);
    void SetRegistrationPoint(int x, int y);
    void SetClipping(bool enabled);
    void SetColor(unsigned int color);
    void SetAlpha(int alpha);
    void SetAnimation(unsigned int animation, bool resetTime, bool resetFrame);
    void SetCurrentFrame(unsigned int frame);
    void ForceLoadResources(bool load);
    NodeSprite* Copy();

    virtual void Update(float deltaTime);
    virtual void Render(unsigned int layer);
    virtual void UpdateZero();
    bool Pin();

  protected:
    friend class NodeBase;
    friend class MenuScene;
    NodeSprite();
    virtual bool Load(const XmlNode* xml);
    virtual ~NodeSprite();

  public:
    void Unpin();
    void SetULRegistration(bool enabled);
    unsigned int currentFrame;
    int registrationX, registrationY;
    int alpha;
    unsigned int color;
    bool clipping;
    bool upperLeft;
    bool looping;
    bool animating;
    Animation* animations;
    unsigned int animationCount;
    int animationIndex;
    float uvLeft;
    float uvTop;
    float uvRight;
    float uvBottom;
    float animationTime;
    unsigned int sourceWidth, sourceHeight;
    float secondsPerFrame;
    bool loadedFromXml;
};

// VTABLE: PURBLEPLACE 0x01037ea0
class NodeButton : public NodeSprite
{
  public:
    virtual void HandleEvent(Event* event);

  protected:
    friend class NodeBase;
    friend class MenuScene;
    NodeButton();
    virtual ~NodeButton();
    virtual bool Load(const XmlNode* xml);

  public:
    unsigned int buttonFPS;
    int state;
    unsigned int downAnimationHandle;
    unsigned int downAnimationResource;
    unsigned int enterAnimationHandle;
    unsigned int enterAnimationResource;
    bool downFeedbackEnabled;
    bool downAnimated;
    bool hoverFeedbackEnabled;
    bool hoverAnimated;
    bool hoverReverseAnimated;
    bool hiddenUntilFocus;
    bool mouseOver;
};

// VTABLE: PURBLEPLACE 0x01034730
class NodeLabel : public NodeSprite
{
  public:
    virtual void Render(unsigned int layer);
    virtual void UpdateZero();
    virtual void HandleEvent(Event* event);
    virtual unsigned int GetAccessState();
    virtual const wchar_t* GetAccessValue() const;
    virtual void SetText(const wchar_t* text, unsigned int length);
    virtual void SetText(const wchar_t* text);
    void SetFont(unsigned int font);
    void SetJustify(int justify);
    void GetTextSize(unsigned int* width, unsigned int* height) const;
    void GetTextWrappedHeight(unsigned int width, unsigned int* outHeight, unsigned int* outWidth);

    int font;
    int justify;
    wchar_t* text;
    unsigned int textCapacity;
    unsigned int textWidth;
    unsigned int textHeight;
    IDirect3DTexture9* textSheet;
    unsigned int sheetWidth;
    unsigned int sheetHeight;
    bool textDirty;
    unsigned int wrappedLineCount;
    unsigned int wrappedWidth;

  protected:
    friend class NodeBase;
    friend class MenuScene;
    NodeLabel();
    virtual ~NodeLabel();
    virtual bool Load(const XmlNode* xml);
};

// VTABLE: PURBLEPLACE 0x01037e14
class NodeNumber : public NodeBase
{
  public:
    NodeNumber();
    virtual ~NodeNumber();

  protected:
    friend class NodeBase;
    virtual bool Load(const XmlNode* xml);
};

// VTABLE: PURBLEPLACE 0x01037e5c
class NodeShot : public NodeSprite
{
  public:
    NodeShot();
    virtual ~NodeShot();

  protected:
    friend class NodeBase;
};
