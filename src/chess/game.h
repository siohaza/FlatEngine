#pragma once

#include <windows.h>
#include <d3dx9math.h>
#include "gamestate.h"
#include "camera.h"
#include "player.h"
#include "pgnparser.h"
#include "str.h"
#include "csound.h"
#include "gamerules.h"
#include "tip.h"
#include "aiboard.h"

class Button;
class Tip;
class DecalMgr;
class AnimationMgr;
class MeshMgr;
class Texture;
template <class T> class Array;

class Game
{
    friend void __stdcall KeyboardProc(unsigned int, bool, bool, void*);
    friend void __stdcall MouseProc(bool, bool, bool, bool, bool, int, int, int, void*);
    friend void __stdcall OnFrameMove(double, float, void*);
    friend INT_PTR CALLBACK OptionsDialogProc(HWND, UINT, WPARAM, LPARAM);
    friend LRESULT __stdcall MsgProc(HWND, UINT, WPARAM, LPARAM, bool*, void*);

  public:
    enum EAnimationType
    {
        ANIMATION_KEY_FRAMED = 0,
        ANIMATION_KEY_FRAMED_PAWN = 1,
        ANIMATION_FADE_OUT = 2,
        ANIMATION_NONE = 0
    };

    struct AnimationEvent
    {
        friend class Game;

      public:
        AnimationEvent();
        AnimationEvent(EAnimationType animationType, const IPiece* piece, int fromX, int fromY, int toX, int toY);

      private:
        EAnimationType m_type;
        const IPiece* m_piece;
        int m_fromX;
        int m_fromY;
        int m_toX;
        int m_toY;
        float m_time;
    };

    int GetDifficulty() const;
    bool IsGameResignable() const;
    bool IsWhitePlayerHuman() const;
    bool IsBlackPlayerHuman() const;
    void SetSelectionIndicatorVisible(bool visible);
    bool GetButtonFocus(int button) const;
    Str GetButtonText(int button) const;
    Str GetTileName(int tileX, int tileY) const;
    Str GetTileDescription(int tileX, int tileY) const;
    Str GetUserDataDirectory(bool createDir) const;
    Str GetAutoContinueFileName(bool createDir) const;
    bool ResumeDefaultSave(const Str& fileName);
    void DiscardDefaultSave();
    void GetTileLocation(int tileX, int tileY, int* x, int* y) const;
    void GetButtonLocation(int button, RECT* rect) const;
    bool GetTileFocus(int tileX, int tileY) const;
    ESide GetCameraSide() const;
    bool IsFlatFlipped() const;
    void SetPlaySound(bool play);
    void LoadSound(CSound** ppSound, const Str& fileName);
    void SetUserOptionPlaySound(bool play);
    bool CanSetAnimationEnabled() const;
    void SetPlayAnimation(bool play);
    void SetUserOptionPlayAnimation(bool play);
    bool IsTipVisible() const;
    Str GetTipText() const;
    void GetTipLocation(RECT* rect) const;
    void EndGame();
    void UpdateCamera(bool immediate);
    bool IsGameBegun() const;
    void AddCheckmateSquare(int x, int y);
    void ResetCheckmateSquares();
    Game(Tip& tip, Button* button1, Button* button2, Button* button3);
    ~Game();
    void SavePrefs();
    void SaveToFile(const Str& fileName, const Array<unsigned char>* data);
    void LoadPrefs();
    void OnFramePreRender(IDirect3DDevice9* device);
    void ShowTip(ETipBubble bubble, const Str& title, const Str& text, float duration);
    void AddWin();
    void AddLoss();
    void AddDraw();
    void OnFrameRenderDecal(DecalMgr& decalMgr);
    void OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr);
    void RenderBoard(IDirect3DDevice9* device, MeshMgr& meshMgr, AnimationMgr& animationMgr, DecalMgr& decalMgr,
                     Texture& texture, IDirect3DTexture9* envMap, const D3DXMATRIX& world, const D3DXMATRIX& projection,
                     bool useEnvironment, bool useReflections, bool flatMode);
    void ShowTipByID(unsigned int tipId, float duration);
    void ShowInvalidMoveTip(Move move);
    void ShowGameOverTip();
    void InitSound();
    void ShowGameOverDialog();
    void ResignGame();
    void ShowStatistics();
    bool ReturnToGame();
    void ProcessGameOver();
    void KeyboardProc(unsigned int key, bool down, bool alt, bool ctrl);
    void MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y,
                   const D3DXMATRIX& world, const D3DXMATRIX& projection);
    void DoDefaultAction(int x, int y);
    void BeginGame(bool whiteHuman, bool blackHuman, bool resume);
    void ExecuteMove(const Move& move);
    bool UndoMoves(int count);
    bool LoadFromFile(const Str& fileName);
    void ProcessRestart();
    bool OnFrameMove(AnimationMgr& animationMgr, float deltaTime);
    void RenderPieces(IDirect3DDevice9* device, MeshMgr& meshMgr, AnimationMgr& animationMgr, DecalMgr& decalMgr,
                      Texture& texture, const D3DXMATRIX& world, const D3DXMATRIX& projection, bool shadowPass,
                      bool mirrorView, bool useEnvironment, bool flatMode, bool transparentPass, bool flatExtraPass);

  private:
    Str GetMeshName(const IPiece* piece, bool usePawn) const;
    void AddAnimationKeyFramed(const IPiece* piece, int fromX, int fromY, int toX, int toY);
    void AddAnimationKeyFramedPawn(const IPiece* piece, int fromX, int fromY, int toX, int toY);
    void AddAnimationFadeOut(const IPiece* piece, int fromX, int fromY, int toX, int toY);

    bool m_prefsLoaded;
    GameState m_state;
    GameRules m_rules;
    IPlayer* m_whitePlayer;
    IPlayer* m_blackPlayer;
    AI::Board m_ai;
    MoveArray m_moves;
    CameraAgent m_camera;
    Tip* m_tip;
    Button* m_buttons[3];
    bool m_restartPending;
    bool m_gameOverPending;
    bool m_playMoveSound;
    bool m_playCheckSound;
    bool m_playCheckmateWinSound;
    float m_checkmateWinTime;
    bool m_playCheckmateLoseSound;
    float m_checkmateLoseTime;
    bool m_forceEventEnd;
    float m_gameOverTime;
    bool m_playPieceTakenSound;
    bool m_hasAnimation;
    int m_checkmateSquares[16][2];
    CSoundManager m_soundManager;
    CSound* m_sounds[11];
    D3DXMATRIX m_worldMatrix;
    D3DXMATRIX m_projectionMatrix;
    CGrowableArray<AnimationEvent> m_animationEvents;
    bool m_resumedDefaultSave;
};
