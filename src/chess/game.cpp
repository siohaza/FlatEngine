#include "game.h"
#include "../runtime/oberlib/vista_api.h"
#include "button.h"
#include "dxut.h"
#include "tip.h"
#include "dxut_shared.h"
#include "csound.h"
#include "prefs.h"
#include "dialog.h"

extern const wchar_t* GAME_NAME;
extern GameInfo g_GameInfo;
extern GamePrefs g_Prefs;
#include <shlobj.h>
#include <shellapi.h>

static const GUID s_folderIdSavedGames = {0x4C5C32FF, 0xBB9D, 0x43b0, {0xB5, 0xB4, 0x2D, 0x72, 0xE5, 0x4E, 0xAA, 0xA4}};

// FUNCTION: CHESS 0x0102ff1a
bool Game::CanSetAnimationEnabled() const
{
    DXUTDeviceSettings settings = DXUTGetDeviceSettings();
    return settings.DeviceType != 3;
}

// FUNCTION: CHESS 0x0102ff4a
bool Game::IsGameResignable() const
{
    return m_state.IsActive() && m_moves.GetCount() > 0;
}

// FUNCTION: CHESS 0x0102ff73
bool Game::IsGameBegun() const
{
    return m_moves.GetCount() > 0;
}

// FUNCTION: CHESS 0x01049331
Game::AnimationEvent::AnimationEvent()
{
    m_type = ANIMATION_NONE;
    m_piece = 0;
    m_fromX = -1;
    m_fromY = -1;
    m_toX = -1;
    m_toY = -1;
    m_time = 0.0f;
}

// FUNCTION: CHESS 0x0104934f
Game::AnimationEvent::AnimationEvent(EAnimationType animationType, const IPiece* piece, int fromX, int fromY, int toX,
                                     int toY)
{
    m_time = 0.0f;
    m_type = animationType;
    m_piece = piece;
    m_fromX = fromX;
    m_fromY = fromY;
    m_toX = toX;
    m_toY = toY;
}

// FUNCTION: CHESS 0x01049382
void Game::SetPlayAnimation(bool play)
{
    if (CanSetAnimationEnabled())
        g_Prefs.m_animationsActive = play;
    else
        g_Prefs.m_animationsActive = false;
}

// FUNCTION: CHESS 0x0104939c
void Game::SetUserOptionPlayAnimation(bool play)
{
    g_Prefs.m_playAnimations = play;
    SetPlayAnimation(play);
}

// FUNCTION: CHESS 0x010493b3
void Game::EndGame()
{
    if (m_whitePlayer)
        m_whitePlayer->SetActive(false);
    if (m_blackPlayer)
        m_blackPlayer->SetActive(false);
    m_state.EndGame();
}

// FUNCTION: CHESS 0x01049434
int Game::GetDifficulty() const
{
    return g_GameInfo.m_difficulty;
}

// FUNCTION: CHESS 0x01049491
Str Game::GetMeshName(const IPiece* piece, bool usePawn) const
{
    Str name(piece->GetSide() == SIDE_WHITE ? L"White" : L"Black");
    int pieceType = 1;
    if (!usePawn)
        pieceType = piece->GetPieceType();
    switch (pieceType)
    {
    case PIECE_PAWN:
        name += L"Pawn";
        break;
    case PIECE_KNIGHT:
        name += L"Knight";
        break;
    case PIECE_BISHOP:
        name += L"Bishop";
        break;
    case PIECE_ROOK:
        name += L"Rook";
        break;
    case PIECE_QUEEN:
        name += L"Queen";
        break;
    case PIECE_KING:
        name += L"King";
        break;
    }
    return name;
}

// FUNCTION: CHESS 0x01049556
ESide Game::GetCameraSide() const
{
    if (!m_whitePlayer->IsHumanPlayer() && m_blackPlayer->IsHumanPlayer())
        return SIDE_BLACK;
    if (g_Prefs.m_autoRotateBoard && m_state.IsActive() && m_whitePlayer->IsHumanPlayer() &&
        m_blackPlayer->IsHumanPlayer() && m_state.GetTurn() == SIDE_BLACK)
        return SIDE_BLACK;
    return SIDE_WHITE;
}

// FUNCTION: CHESS 0x010495b9
bool Game::IsFlatFlipped() const
{
    return !m_whitePlayer->IsHumanPlayer() && m_blackPlayer->IsHumanPlayer();
}

// FUNCTION: CHESS 0x010495df
Str Game::GetTileName(int tileX, int tileY) const
{
    Str name;
    switch (tileX)
    {
    case 0:
        name = L"A";
        break;
    case 1:
        name = L"B";
        break;
    case 2:
        name = L"C";
        break;
    case 3:
        name = L"D";
        break;
    case 4:
        name = L"E";
        break;
    case 5:
        name = L"F";
        break;
    case 6:
        name = L"G";
        break;
    case 7:
        name = L"H";
        break;
    default:
        break;
    }
    switch (tileY)
    {
    case 0:
        name += L"8";
        break;
    case 1:
        name += L"7";
        break;
    case 2:
        name += L"6";
        break;
    case 3:
        name += L"5";
        break;
    case 4:
        name += L"4";
        break;
    case 5:
        name += L"3";
        break;
    case 6:
        name += L"2";
        break;
    case 7:
        name += L"1";
        break;
    default:
        break;
    }
    return name;
}

// FUNCTION: CHESS 0x010496ea
bool Game::IsWhitePlayerHuman() const
{
    if (m_whitePlayer)
        return m_whitePlayer->IsHumanPlayer();
    return false;
}

// FUNCTION: CHESS 0x010496fb
bool Game::IsBlackPlayerHuman() const
{
    if (m_blackPlayer)
        return m_blackPlayer->IsHumanPlayer();
    return false;
}

// FUNCTION: CHESS 0x0104970c
void Game::GetTipLocation(RECT* rect) const
{
    m_tip->GetLocation(rect);
}

// FUNCTION: CHESS 0x0104971d
Str Game::GetTipText() const
{
    return m_tip->GetText();
}

// FUNCTION: CHESS 0x0104973c
bool Game::IsTipVisible() const
{
    return m_tip->IsVisible();
}

// FUNCTION: CHESS 0x01049747
void Game::GetButtonLocation(int button, RECT* rect) const
{
    SetRect(rect, 0, 0, 0, 0);
    switch (button)
    {
    case 0:
        if (m_buttons[0])
            m_buttons[0]->GetLocation(rect);
        break;
    case 1:
        if (m_buttons[1])
            m_buttons[1]->GetLocation(rect);
        break;
    case 2:
        if (m_buttons[2])
            m_buttons[2]->GetLocation(rect);
        break;
    }
}

// FUNCTION: CHESS 0x01049795
Str Game::GetButtonText(int button) const
{
    switch (button)
    {
    case 0:
        if (m_buttons[0])
            return m_buttons[0]->GetText();
        break;
    case 1:
        if (m_buttons[1])
            return m_buttons[1]->GetText();
        break;
    case 2:
        if (m_buttons[2])
            return m_buttons[2]->GetText();
        break;
    }
    return Str(L"");
}

// FUNCTION: CHESS 0x010497e5
bool Game::GetButtonFocus(int button) const
{
    IPlayer* player;
    switch (m_state.GetTurn())
    {
    case SIDE_BLACK:
        if (button != m_blackPlayer->GetSelectionX())
            return false;
        player = m_blackPlayer;
        break;
    case SIDE_WHITE:
        if (button != m_whitePlayer->GetSelectionX())
            return false;
        player = m_whitePlayer;
        break;
    default:
        return false;
    }
    if (player->GetSelectionY() != -1)
        return false;
    return true;
}

// FUNCTION: CHESS 0x01049839
void Game::SetSelectionIndicatorVisible(bool visible)
{
    if (m_whitePlayer)
        m_whitePlayer->SetSelectionIndicatorVisible(visible);
    if (m_blackPlayer)
        m_blackPlayer->SetSelectionIndicatorVisible(visible);
}

// FUNCTION: CHESS 0x01049896
void Game::AddCheckmateSquare(int x, int y)
{
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (m_checkmateSquares[i][0] == -1)
        {
            m_checkmateSquares[i][0] = x;
            m_checkmateSquares[i][1] = y;
            return;
        }
        if (m_checkmateSquares[i][0] == x && m_checkmateSquares[i][1] == y)
            return;
    }
}

// FUNCTION: CHESS 0x010498dc
void Game::ResetCheckmateSquares()
{
    for (int i = 0; i < 16; ++i)
    {
        m_checkmateSquares[i][1] = -1;
        m_checkmateSquares[i][0] = -1;
    }
}

// FUNCTION: CHESS 0x010499bf
void Game::LoadSound(CSound** ppSound, const Str& fileName)
{
    FileMgrBuffer buffer;
    buffer.m_pData = 0;
    buffer.m_nSize = 0;
    Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(fileName, buffer);
    if (buffer.m_pData)
    {
        GUID guid = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
        m_soundManager.CreateFromMemory2(ppSound, static_cast<unsigned char*>(buffer.m_pData), buffer.m_nSize, 0, guid,
                                         1);
    }
}

// FUNCTION: CHESS 0x01049a4e
void Game::SetPlaySound(bool play)
{
    if (m_soundManager.m_pDSound)
        g_Prefs.m_soundActive = play;
    else
        g_Prefs.m_soundActive = false;
}

// FUNCTION: CHESS 0x01049a6b
void Game::SetUserOptionPlaySound(bool play)
{
    g_Prefs.m_playSound = play;
    SetPlaySound(play);
}

// FUNCTION: CHESS 0x01049a82
INT_PTR CALLBACK GameOverDialogProcPVP(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hDlg);
        unsigned int textId = 102;
        switch (g_GameInfo.m_gameResult)
        {
        case 2:
            textId = 103;
            break;
        case 3:
            textId = 104;
            break;
        case 4:
            textId = 105;
            break;
        case 5:
            textId = 106;
            break;
        case 6:
            textId = 107;
            break;
        case 7:
            textId = 108;
            break;
        case 8:
            textId = 109;
            break;
        case 9:
            textId = 110;
            break;
        case 10:
            textId = 111;
            break;
        default:
            break;
        }
        Str text(textId);
        SetDlgItemTextW(hDlg, 1041, text.text);
        return 1;
    }
    if (message == 0x111)
    {
        if (wParam == 2)
        {
            DialogHelper::DismissDialog(hDlg, 2);
            return 1;
        }
        if (wParam == 3)
        {
            DialogHelper::DismissDialog(hDlg, 3);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x01049e23
Str Game::GetUserDataDirectory(bool createDir) const
{
    PWSTR path = 0;
    if (SHGetKnownFolderPath(s_folderIdSavedGames, 0, 0, &path) < 0)
        return Str();
    Str result(path);
    CoTaskMemFree(path);
    Str sub1(0x74);
    if (!createDir)
    {
        result += sub1;
        Str sub2(0x75);
        result += sub2;
        return result;
    }
    result += sub1;
    if (!CreateDirectoryW(result.text, 0))
    {
        if (GetLastError() != ERROR_ALREADY_EXISTS)
            return Str();
    }
    else if (SHSetLocalizedName(result.text, L"%SystemRoot%\\System32\\gameux.dll", 10046) < 0)
    {
        return Str();
    }
    Str sub2(0x75);
    result += sub2;
    if (CreateDirectoryW(result.text, 0))
    {
        const wchar_t* commandLine = GetCommandLineW();
        if (commandLine)
        {
            int argc = 0;
            wchar_t** argv = CommandLineToArgvW(commandLine, &argc);
            if (argv)
            {
                if (argc > 0)
                    SHSetLocalizedName(result.text, argv[0], 170);
                LocalFree(argv);
            }
        }
    }
    else if (GetLastError() != ERROR_ALREADY_EXISTS)
    {
        return Str();
    }
    return result;
}

// FUNCTION: CHESS 0x01049fae
Str Game::GetAutoContinueFileName(bool createDir) const
{
    Str directory = GetUserDataDirectory(createDir);
    if (directory.length)
    {
        directory += L"\\";
        Str fileName(0xC8);
        directory += fileName;
        return directory;
    }
    return Str();
}

// FUNCTION: CHESS 0x0104a099
INT_PTR CALLBACK LoseDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (message == 0x110)
    {
        DialogHelper::CenterDialog(hDlg);
        unsigned int textId = 173;
        unsigned int titleId = 62151;
        if (g_GameInfo.m_gameResult > 2 && static_cast<unsigned int>(g_GameInfo.m_gameResult - 7) <= 3)
        {
            textId = 174;
            titleId = 62152;
        }
        Str text(textId);
        SetDlgItemTextW(hDlg, 1097, text.text);
        Str title(titleId);
        SetDlgItemTextW(hDlg, 1094, title.text);
        return 1;
    }
    if (message == 0x111)
    {
        if (wParam == 2)
        {
            DialogHelper::DismissDialog(hDlg, 2);
            return 1;
        }
        if (wParam == 1081)
        {
            DialogHelper::DismissDialog(hDlg, 1081);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x0104a9b9
void Game::UpdateCamera(bool immediate)
{
    if ((g_GameInfo.m_blackHuman || g_GameInfo.m_whiteHuman) &&
        (!immediate || g_Prefs.m_returnToNeutral ||
         (g_Prefs.m_autoRotateBoard && g_GameInfo.m_blackHuman && g_GameInfo.m_whiteHuman)))
    {
        m_camera.m_whiteSide = GetCameraSide() == SIDE_WHITE;
        m_camera.CancelCameraAnimation();
        m_camera.StartCameraAnimation(0.1f, 0.7f);
    }
}

// FUNCTION: CHESS 0x0104aa34
void Game::GetTileLocation(int tileX, int tileY, int* x, int* y) const
{
    if (!x || !y)
        return;
    D3DXVECTOR3 tilePosition;
    tilePosition.x = tileX * 5.0 - 17.5;
    tilePosition.y = 0.0f;
    tilePosition.z = tileY * 5.0 - 17.5;
    D3DXVECTOR3 worldPosition;
    D3DXVec3TransformCoord(&worldPosition, &tilePosition, &m_worldMatrix);
    D3DXVECTOR3 screenPosition;
    D3DXVec3TransformCoord(&screenPosition, &worldPosition, &m_projectionMatrix);
    RECT rect;
    POINT point;
    if (GetClientRect(DXUTGetHWND(), &rect) == TRUE)
    {
        double width = rect.right - rect.left;
        point.x = static_cast<int>(width * (screenPosition.x * 0.5 + 0.5));
        point.y = static_cast<int>((0.5 - screenPosition.y * 0.5) * static_cast<float>(rect.bottom - rect.top));
    }
    else
    {
        point.x = 0;
        point.y = 0;
    }
    if (ClientToScreen(DXUTGetHWND(), &point) == TRUE)
    {
        *x = point.x;
        *y = point.y;
    }
    else
    {
        *x = 0;
        *y = 0;
    }
}

// FUNCTION: CHESS 0x0104ab31
Str Game::GetTileDescription(int tileX, int tileY) const
{
    Str description = GetTileName(tileX, tileY);
    const IPiece* piece = 0;
    if (m_state.GetBoardCount() - 1 >= 0)
        piece = m_state.GetBoard().GetPiece(tileX, tileY);
    if (piece == 0)
    {
        description += L": Empty";
    }
    else
    {
        description += L":";
        switch (piece->GetSide())
        {
        case SIDE_WHITE:
            description += L" White";
            break;
        case SIDE_BLACK:
            description += L" Black";
            break;
        }
        switch (piece->GetPieceType())
        {
        case PIECE_PAWN:
            description += L" Pawn";
            break;
        case PIECE_KNIGHT:
            description += L" Knight";
            break;
        case PIECE_BISHOP:
            description += L" Bishop";
            break;
        case PIECE_ROOK:
            description += L" Rook";
            break;
        case PIECE_QUEEN:
            description += L" Queen";
            break;
        case PIECE_KING:
            description += L" King";
            break;
        }
    }
    return description;
}

// FUNCTION: CHESS 0x0104ac0c
bool Game::GetTileFocus(int tileX, int tileY) const
{
    if (m_state.GetBoardCount() - 1 < 0)
        return false;
    IPlayer* player;
    switch (m_state.GetTurn())
    {
    case SIDE_BLACK:
        if (tileX != m_blackPlayer->GetSelectionX())
            return false;
        player = m_blackPlayer;
        break;
    case SIDE_WHITE:
        if (tileX != m_whitePlayer->GetSelectionX())
            return false;
        player = m_whitePlayer;
        break;
    default:
        return false;
    }
    if (tileY != player->GetSelectionY())
        return false;
    return true;
}

// FUNCTION: CHESS 0x0104ceb7
void Game::AddAnimationKeyFramed(const IPiece* piece, int fromX, int fromY, int toX, int toY)
{
    m_animationEvents.Add(AnimationEvent(ANIMATION_KEY_FRAMED, piece, fromX, fromY, toX, toY));
}

// FUNCTION: CHESS 0x0104ceec
void Game::AddAnimationKeyFramedPawn(const IPiece* piece, int fromX, int fromY, int toX, int toY)
{
    m_animationEvents.Add(AnimationEvent(ANIMATION_KEY_FRAMED_PAWN, piece, fromX, fromY, toX, toY));
}

// FUNCTION: CHESS 0x0104cf21
void Game::AddAnimationFadeOut(const IPiece* piece, int fromX, int fromY, int toX, int toY)
{
    m_animationEvents.Add(AnimationEvent(ANIMATION_FADE_OUT, piece, fromX, fromY, toX, toY));
}

template class CGrowableArray<Game::AnimationEvent>;
