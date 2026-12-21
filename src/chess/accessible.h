#pragma once

#include <windows.h>
#include <ole2.h>
#include <oleauto.h>
#include <oleacc.h>

class Game;

class AccessibleBase : public IAccessible
{
  public:
    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetTypeInfoCount(unsigned int* pctinfo);
    virtual long __stdcall GetTypeInfo(unsigned int iTInfo, unsigned long lcid, ITypeInfo** ppTInfo);
    virtual long __stdcall GetIDsOfNames(const GUID& riid, LPOLESTR* rgszNames, unsigned int cNames, unsigned long lcid,
                                         long* rgDispId);
    virtual long __stdcall Invoke(long dispIdMember, const GUID& riid, unsigned long lcid, unsigned short wFlags,
                                  DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo,
                                  unsigned int* puArgErr);
    virtual long __stdcall get_accParent(IDispatch** ppdispParent);
    virtual long __stdcall get_accChildCount(long* pcountChildren);
    virtual long __stdcall get_accChild(VARIANT varChild, IDispatch** ppdispChild);
    virtual long __stdcall get_accName(VARIANT varChild, BSTR* pszName);
    virtual long __stdcall get_accValue(VARIANT varChild, BSTR* pszValue);
    virtual long __stdcall get_accDescription(VARIANT varChild, BSTR* pszDescription);
    virtual long __stdcall get_accRole(VARIANT varChild, VARIANT* pvarRole);
    virtual long __stdcall get_accState(VARIANT varChild, VARIANT* pvarState);
    virtual long __stdcall get_accHelp(VARIANT varChild, BSTR* pszHelp);
    virtual long __stdcall get_accHelpTopic(BSTR* pszHelpFile, VARIANT varChild, long* pidTopic);
    virtual long __stdcall get_accKeyboardShortcut(VARIANT varChild, BSTR* pszKeyboardShortcut);
    virtual long __stdcall get_accFocus(VARIANT* pvarChild);
    virtual long __stdcall get_accSelection(VARIANT* pvarSelectedChildren);
    virtual long __stdcall get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction);
    virtual long __stdcall accSelect(long flagsSelect, VARIANT varChild);
    virtual long __stdcall accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild);
    virtual long __stdcall accNavigate(long navDir, VARIANT varStart, VARIANT* pvarEndUpAt);
    virtual long __stdcall accHitTest(long xLeft, long yTop, VARIANT* pvarChild);
    virtual long __stdcall accDoDefaultAction(VARIANT varChild);
    virtual long __stdcall put_accName(VARIANT varChild, BSTR szName);
    virtual long __stdcall put_accValue(VARIANT varChild, BSTR szValue);
};

class AccessibleButton : public AccessibleBase
{
  public:
    AccessibleButton(IAccessible* parent, Game* game, int id);
    ~AccessibleButton() {}

    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetTypeInfoCount(unsigned int* pctinfo);
    virtual long __stdcall Invoke(long dispIdMember, const GUID& riid, unsigned long lcid, unsigned short wFlags,
                                  DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo,
                                  unsigned int* puArgErr);
    virtual long __stdcall get_accParent(IDispatch** ppdispParent);
    virtual long __stdcall get_accName(VARIANT varChild, BSTR* pszName);
    virtual long __stdcall get_accRole(VARIANT varChild, VARIANT* pvarRole);
    virtual long __stdcall get_accState(VARIANT varChild, VARIANT* pvarState);
    virtual long __stdcall get_accDescription(VARIANT varChild, BSTR* pszDescription);
    virtual long __stdcall get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction);
    virtual long __stdcall accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild);
    virtual long __stdcall accHitTest(long xLeft, long yTop, VARIANT* pvarChild);
    virtual long __stdcall accDoDefaultAction(VARIANT varChild);

  private:
    long m_refCount;
    IAccessible* m_parent;
    Game* m_game;
    int m_id;
};

class AccessibleTip : public AccessibleBase
{
  public:
    AccessibleTip(IAccessible* parent, Game* game);
    ~AccessibleTip() {}

    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall get_accChildCount(long* pcountChildren);
    virtual long __stdcall get_accChild(VARIANT varChild, IDispatch** ppdispChild);
    virtual long __stdcall get_accParent(IDispatch** ppdispParent);
    virtual long __stdcall get_accName(VARIANT varChild, BSTR* pszName);
    virtual long __stdcall get_accValue(VARIANT varChild, BSTR* pszValue);
    virtual long __stdcall get_accRole(VARIANT varChild, VARIANT* pvarRole);
    virtual long __stdcall get_accHelpTopic(BSTR* pszHelpFile, VARIANT varChild, long* pidTopic);
    virtual long __stdcall get_accKeyboardShortcut(VARIANT varChild, BSTR* pszKeyboardShortcut);
    virtual long __stdcall get_accDescription(VARIANT varChild, BSTR* pszDescription);
    virtual long __stdcall get_accState(VARIANT varChild, VARIANT* pvarState);
    virtual long __stdcall accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild);
    virtual long __stdcall accHitTest(long xLeft, long yTop, VARIANT* pvarChild);
    virtual long __stdcall get_accSelection(VARIANT* pvarSelectedChildren);
    virtual long __stdcall accSelect(long flagsSelect, VARIANT varChild);
    virtual long __stdcall accNavigate(long navDir, VARIANT varStart, VARIANT* pvarEndUpAt);

  private:
    long m_refCount;
    IAccessible* m_parent;
    Game* m_game;
};

class AccessibleTile : public AccessibleBase
{
  public:
    AccessibleTile(IAccessible* parent, Game* game, int x, int y);
    ~AccessibleTile() {}

    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall get_accParent(IDispatch** ppdispParent);
    virtual long __stdcall get_accName(VARIANT varChild, BSTR* pszName);
    virtual long __stdcall get_accRole(VARIANT varChild, VARIANT* pvarRole);
    virtual long __stdcall get_accState(VARIANT varChild, VARIANT* pvarState);
    virtual long __stdcall get_accDescription(VARIANT varChild, BSTR* pszDescription);
    virtual long __stdcall accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild);
    virtual long __stdcall accHitTest(long xLeft, long yTop, VARIANT* pvarChild);
    virtual long __stdcall accDoDefaultAction(VARIANT varChild);
    virtual long __stdcall get_accFocus(VARIANT* pvarChild);
    virtual long __stdcall get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction);

  private:
    long m_refCount;
    IAccessible* m_parent;
    Game* m_game;
    int m_x;
    int m_y;
};

class AccessibleGame : public AccessibleBase
{
  public:
    AccessibleGame(HWND hwnd, Game* game);
    ~AccessibleGame();

    virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall get_accParent(IDispatch** ppdispParent);
    virtual long __stdcall get_accChildCount(long* pcountChildren);
    virtual long __stdcall get_accChild(VARIANT varChild, IDispatch** ppdispChild);
    virtual long __stdcall get_accName(VARIANT varChild, BSTR* pszName);
    virtual long __stdcall get_accDescription(VARIANT varChild, BSTR* pszDescription);
    virtual long __stdcall get_accRole(VARIANT varChild, VARIANT* pvarRole);
    virtual long __stdcall get_accState(VARIANT varChild, VARIANT* pvarState);
    virtual long __stdcall get_accHelp(VARIANT varChild, BSTR* pszHelp);
    virtual long __stdcall get_accHelpTopic(BSTR* pszHelpFile, VARIANT varChild, long* pidTopic);
    virtual long __stdcall get_accKeyboardShortcut(VARIANT varChild, BSTR* pszKeyboardShortcut);
    virtual long __stdcall get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction);
    virtual long __stdcall accSelect(long flagsSelect, VARIANT varChild);
    virtual long __stdcall accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild);
    virtual long __stdcall accNavigate(long navDir, VARIANT varStart, VARIANT* pvarEndUpAt);
    virtual long __stdcall accHitTest(long xLeft, long yTop, VARIANT* pvarChild);
    virtual long __stdcall accDoDefaultAction(VARIANT varChild);

  private:
    long m_refCount;
    HWND m_hwnd;
    Game* m_game;
    AccessibleTip* m_tip;
    AccessibleTile* m_tiles[64];
    AccessibleButton* m_buttons[3];
};
