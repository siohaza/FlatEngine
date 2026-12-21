#pragma once
#include <wchar.h>
#include "../purbleplace/tips.h"
#include "uicanvas.h"
#include "gamesolitaire.h"

class UISolitaireCanvas : public UICanvas
{
  public:
    UISolitaireCanvas();
    virtual ~UISolitaireCanvas();
    virtual void HandleEvent(Event* event);
    virtual bool Load(const XmlNode* node, NodeBase* parent);
    virtual void Update(float elapsed);
    void SetSolitaireState(ESolitaireState state);
    void SetFocusOnLayout(unsigned int index);
    void SetAccessable(bool accessible);
    void ShowTipMessage(wchar_t* message);
    void HideTipMessage();
    void DestroyLastTip();

    NodeBase* m_chooseLayoutBackground;
    NodeBase* m_layoutButtons[6];
    NodeBase* m_tipNode;
    NodeBase* m_title;
    NodeBase* m_titleShadow;
    NodeBase* m_titleButtons[6];
    NodeBase* m_titleShadowButtons[6];
    NodeBase* m_exitButton;
    NodeBase* m_exitLabel;
    TipManager* m_tipManager;
    bool m_pendingLayoutRestart;
};
