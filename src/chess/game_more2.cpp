#include "game.h"
#include "tip.h"
#include "button.h"
#include "dialog.h"
#include "prefs.h"
#include "dxut.h"
#include "managers.h"
#include "animationmgr.h"
#include "array.h"
#include "gamerules.h"
#include "settingsdlg.h"
#include <windows.h>

extern Game* g_pGame;
extern GamePrefs g_Prefs;
extern GameInfo g_GameInfo;
void __stdcall DXUTPause(bool pauseTime, bool pauseRendering);
double __stdcall DXUTGetTime();

int ExitID;
int NewGHID;
int NewGCID;

// FUNCTION: CHESS 0x01049cbe
void Game::SaveToFile(const Str& fileName, const Array<unsigned char>* data)
{
    PGNParser parser;
    parser.ClearMoveList();
    for (int i = 0; i < m_moves.GetSize(); ++i)
    {
        const Move& move = m_moves[i];
        parser.AddMove(static_cast<EMoveType>(move.moveType), move.fromX, move.fromY, move.toX, move.toY);
        Str debugText;
        debugText.Format(L"%d %d %d %d %d\n", move.moveType, move.fromX, move.fromY, move.toX, move.toY);
    }
    parser.m_whiteHuman = m_whitePlayer->IsHumanPlayer();
    parser.m_blackHuman = m_blackPlayer->IsHumanPlayer();
    parser.m_difficulty = g_GameInfo.m_difficulty;
    Str playerName(0xAA);
    parser.WriteFile(fileName, data, playerName.text, fileName.text, 0, 0);
}

// FUNCTION: CHESS 0x0104cf56
void Game::BeginGame(bool whiteHuman, bool blackHuman, bool resume)
{
    m_resumedDefaultSave = false;
    m_gameOverPending = false;
    g_GameInfo.m_whiteHuman = whiteHuman;
    g_GameInfo.m_blackHuman = blackHuman;
    g_GameInfo.m_computerResultPending = blackHuman ^ whiteHuman;
    m_ai.SetDifficulty(g_Prefs.m_difficulty);
    if (m_whitePlayer)
        m_whitePlayer->SetActive(false);
    if (m_blackPlayer)
        m_blackPlayer->SetActive(false);
    delete m_whitePlayer;
    delete m_blackPlayer;
    m_whitePlayer = 0;
    m_blackPlayer = 0;

    if (whiteHuman)
    {
        LocalPlayer* player = new LocalPlayer(SIDE_WHITE);
        if (DXUTGetOverrideMediaCenter())
        {
            if (m_buttons[0])
                player->SetMCEButtonHotspot(NewGCID, m_buttons[0]->m_hotspot[0], m_buttons[0]->m_hotspot[1],
                                            m_buttons[0]->m_hotspot[2], m_buttons[0]->m_hotspot[3]);
            if (m_buttons[1])
                player->SetMCEButtonHotspot(NewGHID, m_buttons[1]->m_hotspot[0], m_buttons[1]->m_hotspot[1],
                                            m_buttons[1]->m_hotspot[2], m_buttons[1]->m_hotspot[3]);
            if (m_buttons[2])
                player->SetMCEButtonHotspot(ExitID, m_buttons[2]->m_hotspot[0], m_buttons[2]->m_hotspot[1],
                                            m_buttons[2]->m_hotspot[2], m_buttons[2]->m_hotspot[3]);
        }
        m_whitePlayer = player;
    }
    else
    {
        m_whitePlayer = new ComputerPlayer(SIDE_WHITE, &m_ai);
    }

    if (blackHuman)
    {
        LocalPlayer* player = new LocalPlayer(SIDE_BLACK);
        if (DXUTGetOverrideMediaCenter())
        {
            if (m_buttons[0])
                player->SetMCEButtonHotspot(NewGCID, m_buttons[0]->m_hotspot[0], m_buttons[0]->m_hotspot[1],
                                            m_buttons[0]->m_hotspot[2], m_buttons[0]->m_hotspot[3]);
            if (m_buttons[1])
                player->SetMCEButtonHotspot(NewGHID, m_buttons[1]->m_hotspot[0], m_buttons[1]->m_hotspot[1],
                                            m_buttons[1]->m_hotspot[2], m_buttons[1]->m_hotspot[3]);
            if (m_buttons[2])
                player->SetMCEButtonHotspot(ExitID, m_buttons[2]->m_hotspot[0], m_buttons[2]->m_hotspot[1],
                                            m_buttons[2]->m_hotspot[2], m_buttons[2]->m_hotspot[3]);
        }
        m_blackPlayer = player;
    }
    else
    {
        m_blackPlayer = new ComputerPlayer(SIDE_BLACK, &m_ai);
    }

    m_moves.Clear();
    m_ai.ResetBoard();
    m_animationEvents.SetSize(0);
    m_state.BeginGame();
    m_camera.FinishCameraAnimation();
    m_camera.m_whiteSide = whiteHuman || !blackHuman;
    m_camera.SetCurrentCameraPosition(1.5707964f, 0.0f);
    m_camera.StartCameraAnimation(1.0f, 2.0f);
    m_tip->Hide();
    if (resume)
    {
        if (m_whitePlayer)
            m_whitePlayer->SetActive(true);
    }
}

// FUNCTION: CHESS 0x0104d322
void Game::ExecuteMove(const Move& move)
{
    m_state.SubmitMove(move);
    m_moves.Add(move);
    EMoveResult result = m_ai.NotifyMove(move);
    if (result != 0 && result != 6)
    {
        if (result == 1)
        {
            g_GameInfo.m_gameResult = (m_state.GetTurn() == SIDE_WHITE) + 1;
            bool turnBlack = m_state.GetTurn() != 0;
            if ((turnBlack || g_GameInfo.m_whiteHuman) && (!turnBlack || !g_GameInfo.m_whiteHuman))
                AddLoss();
            else
                AddWin();
        }
        else if (result >= 2 && result <= 5)
        {
            g_GameInfo.m_gameResult = result + 5;
            AddDraw();
        }

        ResetCheckmateSquares();
        int squares[16][2];
        int count = 0;
        ESide side = SIDE_WHITE;
        switch (g_GameInfo.m_gameResult)
        {
        case 1:
            side = SIDE_BLACK;
            count = m_rules.GetCheckmateSquares(m_state.GetBoard(), side, squares);
            break;
        case 2:
            side = SIDE_WHITE;
            count = m_rules.GetCheckmateSquares(m_state.GetBoard(), side, squares);
            break;
        case 7:
            side = m_state.GetTurn();
            count = m_rules.GetCheckmateSquares(m_state.GetBoard(), side, squares);
            break;
        default:
            break;
        }
        for (int i = 0; i < count; ++i)
            AddCheckmateSquare(squares[i][0], squares[i][1]);
        EndGame();
        SavePrefs();
        m_gameOverPending = true;
        float time = static_cast<float>(DXUTGetTime());
        m_gameOverTime = time + 4.0f;
    }

    int moveType = move.moveType;
    if (moveType == 6)
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.toX, move.toY);
        AddAnimationKeyFramed(piece, move.fromX, move.fromY, move.toX, move.toY);
        const IPiece* lastPiece = m_state.GetLastBoard().GetPiece(move.toX, move.toY);
        if (!lastPiece)
            return;
        m_hasAnimation = true;
        AddAnimationFadeOut(lastPiece, move.fromX, move.fromY, move.toX, move.toY);
    }
    else if (moveType == 7)
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.toX, move.toY);
        AddAnimationKeyFramed(piece, move.fromX, move.fromY, move.toX, move.toY);
        m_hasAnimation = true;
        if (piece->GetSide() == SIDE_WHITE)
        {
            const IPiece* captured = m_state.GetLastBoard().GetPiece(move.toX, move.toY + 1);
            AddAnimationFadeOut(captured, move.fromX, move.fromY, move.toX, move.toY + 1);
        }
        else
        {
            const IPiece* captured = m_state.GetLastBoard().GetPiece(move.toX, move.toY - 1);
            AddAnimationFadeOut(captured, move.fromX, move.fromY, move.toX, move.toY - 1);
        }
    }
    else if (moveType == 8)
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.toX, move.toY);
        AddAnimationKeyFramed(piece, move.fromX, move.fromY, move.toX, move.toY);
        if (move.toX < move.fromX)
        {
            const IPiece* rook = m_state.GetBoard().GetPiece(3, move.toY);
            AddAnimationKeyFramed(rook, 0, move.toY, 3, move.toY);
        }
        else
        {
            const IPiece* rook = m_state.GetBoard().GetPiece(5, move.toY);
            AddAnimationKeyFramed(rook, 7, move.toY, 5, move.toY);
        }
    }
    else if (static_cast<unsigned int>(moveType - 9) <= 3)
    {
        const IPiece* piece = m_state.GetBoard().GetPiece(move.toX, move.toY);
        AddAnimationKeyFramedPawn(piece, move.fromX, move.fromY, move.toX, move.toY);
    }
}

// FUNCTION: CHESS 0x0104d654
bool Game::UndoMoves(int count)
{
    if (!m_whitePlayer || !m_blackPlayer)
        return false;
    if (count > 0 && g_GameInfo.m_blackHuman && g_GameInfo.m_whiteHuman)
    {
        if (m_whitePlayer->HasMove())
        {
            if (count == g_GameInfo.m_whiteKeyExtraInfo)
                return false;
        }
        else if (m_blackPlayer->HasMove() && count == g_GameInfo.m_blackKeyExtraInfo)
        {
            return false;
        }
    }
    m_whitePlayer->SetActive(false);
    m_blackPlayer->SetActive(false);
    int undoCount = 0;
    if (!m_whitePlayer->IsHumanPlayer() || !m_blackPlayer->IsHumanPlayer())
    {
        if (!m_whitePlayer->IsHumanPlayer() || m_blackPlayer->IsHumanPlayer())
        {
            if (m_whitePlayer->IsHumanPlayer() || !m_blackPlayer->IsHumanPlayer())
            {
                if (!m_whitePlayer->IsHumanPlayer() && !m_blackPlayer->IsHumanPlayer())
                    undoCount = 2;
            }
            else
            {
                undoCount = (m_state.GetTurn() != 0) + 1;
            }
        }
        else
        {
            undoCount = m_state.GetTurn() == 0;
        }
        ++undoCount;
    }
    while (undoCount > 0)
    {
        m_state.UndoMove();
        if (m_moves.GetSize() > 0)
        {
            m_moves.Pop();
            m_ai.UndoMove();
        }
        --undoCount;
    }
    ESide turn = m_state.GetTurn();
    if (turn == SIDE_BLACK)
    {
        m_whitePlayer->SetActive(false);
        m_blackPlayer->SetActive(true);
    }
    else if (turn == SIDE_WHITE)
    {
        m_whitePlayer->SetActive(true);
        m_blackPlayer->SetActive(false);
    }
    m_animationEvents.SetSize(0);
    UpdateCamera(true);
    m_gameOverPending = false;
    return true;
}

// FUNCTION: CHESS 0x0104d7d1
bool Game::LoadFromFile(const Str& fileName)
{
    PGNParser parser;
    if (parser.ReadFile(fileName) != READ_OK)
    {
        DXUTPause(true, true);
        SharedDialogs::CorruptSaveDialog::Show();
        DXUTPause(false, false);
        return false;
    }
    g_Prefs.m_difficulty = parser.m_difficulty;
    BeginGame(parser.m_whiteHuman, parser.m_blackHuman, false);
    int played = 0;
    while (parser.GetMoveCount() > 0)
    {
        EPieceType pieceType;
        int toX;
        int toY;
        int fromX;
        int fromY;
        bool castleKing;
        bool castleQueen;
        bool promotion;
        EPieceType promotionPiece;
        if (parser.GetMoveParameters(&pieceType, &toX, &toY, &fromX, &fromY, &castleKing, &castleQueen, &promotion,
                                     &promotionPiece) != READ_OK)
        {
            BeginGame(parser.m_whiteHuman, parser.m_blackHuman, true);
            DXUTPause(true, true);
            SharedDialogs::CorruptSaveDialog::Show();
            DXUTPause(false, false);
            return false;
        }
        int originX = -1;
        int originY = -1;
        const Board& board = m_state.GetBoard();
        m_rules.GetMoveOrigin(board, &originX, &originY, &toX, &toY, pieceType, fromX, fromY, castleKing, castleQueen,
                              m_state.GetTurn());
        Move move = m_rules.ConvertToMove(m_state.GetBoard(), originX, originY, toX, toY);
        if (promotion)
        {
            switch (promotionPiece)
            {
            case PIECE_KNIGHT:
                move.moveType = MOVE_PROMOTE_KNIGHT;
                break;
            case PIECE_BISHOP:
                move.moveType = MOVE_PROMOTE_BISHOP;
                break;
            case PIECE_ROOK:
                move.moveType = MOVE_PROMOTE_ROOK;
                break;
            case PIECE_QUEEN:
                move.moveType = MOVE_PROMOTE_QUEEN;
                break;
            default:
                BeginGame(parser.m_whiteHuman, parser.m_blackHuman, true);
                DXUTPause(true, true);
                SharedDialogs::CorruptSaveDialog::Show();
                DXUTPause(false, false);
                return false;
            }
        }
        if (!m_rules.ValidateMove(m_state.GetBoard(), move))
        {
            BeginGame(parser.m_whiteHuman, parser.m_blackHuman, true);
            DXUTPause(true, true);
            SharedDialogs::CorruptSaveDialog::Show();
            DXUTPause(false, false);
            return false;
        }
        ExecuteMove(move);
        m_animationEvents.SetSize(0);
        ++played;
        m_gameOverPending = false;
        if (played >= parser.GetMoveCount())
            break;
    }

    if (!m_state.IsActive())
    {
        m_whitePlayer->SetActive(false);
        m_blackPlayer->SetActive(false);
    }
    else
    {
        int count = parser.GetMoveCount();
        int parity = count & 0x80000001;
        bool even = parity == 0;
        if (parity < 0)
            even = (((parity - 1) | 0xFFFFFFFE) == -1);
        if (even)
        {
            m_whitePlayer->SetActive(true);
            m_blackPlayer->SetActive(false);
        }
        else
        {
            m_whitePlayer->SetActive(false);
            m_blackPlayer->SetActive(true);
        }
    }
    UpdateCamera(false);
    return true;
}

// FUNCTION: CHESS 0x0104da00
void Game::ProcessRestart()
{
    if (m_restartPending)
    {
        m_restartPending = false;
        m_animationEvents.SetSize(0);
        if (m_whitePlayer->IsHumanPlayer() && m_blackPlayer->IsHumanPlayer())
        {
            BeginGame(true, true, true);
        }
        else if (g_Prefs.m_playAsWhite)
        {
            BeginGame(true, false, true);
        }
        else
        {
            BeginGame(false, true, true);
        }
    }
}

// FUNCTION: CHESS 0x0104da5a
bool Game::OnFrameMove(AnimationMgr& animationMgr, float deltaTime)
{
    bool changed = m_tip->OnFrameMove(deltaTime);
    if (m_playMoveSound)
    {
        m_playMoveSound = false;
        int index = DXUTGetRandom() % 6;
        CSound* sound = m_sounds[4 + index];
        if (sound)
            sound->Play(0, 0, 0, -1, 0);
    }
    if (m_playCheckSound)
    {
        m_playCheckSound = false;
        if (m_sounds[0])
            m_sounds[0]->Play(0, 0, 0, -1, 0);
    }
    if (m_playCheckmateWinSound)
    {
        m_playCheckmateWinSound = false;
        m_checkmateWinTime = static_cast<float>(DXUTGetTime()) + 2.5f;
        if (m_sounds[2])
            m_sounds[2]->Play(0, 0, 0, -1, 0);
    }
    if (m_playCheckmateLoseSound)
    {
        m_playCheckmateLoseSound = false;
        m_checkmateLoseTime = static_cast<float>(DXUTGetTime()) + 1.0f;
        if (m_sounds[1])
            m_sounds[1]->Play(0, 0, 0, -1, 0);
    }
    if (m_playPieceTakenSound)
    {
        m_playPieceTakenSound = false;
        if (m_sounds[10])
            m_sounds[10]->Play(0, 0, 0, -1, 0);
    }

    if (m_animationEvents.GetSize() > 0)
    {
        int count = m_animationEvents.GetSize();
        for (int i = 0; i < count; ++i)
            m_animationEvents.GetAt(i).m_time += deltaTime;
        for (int i = count - 1; i >= 0; --i)
        {
            AnimationEvent& event = m_animationEvents.GetAt(i);
            if (!g_Prefs.m_animationsActive || m_forceEventEnd ||
                (event.m_type <= ANIMATION_FADE_OUT &&
                 animationMgr.GetLength(event.m_toX - event.m_fromX, event.m_toY - event.m_fromY) < event.m_time))
            {
                m_animationEvents.Remove(i);
            }
        }
        if (m_animationEvents.GetSize() == 0)
        {
            if (g_Prefs.m_soundActive)
            {
                if (m_gameOverPending)
                {
                    if ((g_GameInfo.m_whiteHuman && g_GameInfo.m_blackHuman) ||
                        (!g_GameInfo.m_whiteHuman && !g_GameInfo.m_blackHuman))
                    {
                        m_playCheckmateWinSound = true;
                    }
                    else
                    {
                        ESide side = g_GameInfo.m_whiteHuman ? SIDE_WHITE : SIDE_BLACK;
                        if (!m_rules.IsKingInCheck(m_state.GetBoard(), side, 0))
                            m_playCheckmateWinSound = true;
                        else
                            m_playCheckmateLoseSound = true;
                    }
                }
                if (!m_playCheckmateWinSound && !m_playCheckmateLoseSound &&
                    m_rules.IsKingInCheck(m_state.GetBoard(), m_state.GetTurn(), 0))
                {
                    m_playCheckSound = true;
                    m_hasAnimation = false;
                }
                if (m_hasAnimation)
                {
                    if (!m_playCheckmateWinSound && !m_playCheckmateLoseSound && !m_playCheckSound)
                    {
                        m_hasAnimation = false;
                        m_playPieceTakenSound = true;
                    }
                }
                if (!m_playCheckmateWinSound && !m_playCheckmateLoseSound && !m_playCheckSound &&
                    !m_playPieceTakenSound)
                {
                    m_playMoveSound = true;
                }
            }
            UpdateCamera(true);
            changed = true;
            m_forceEventEnd = false;
        }
        else
        {
            m_forceEventEnd = false;
            changed = true;
        }
    }
    else if (m_state.IsActive())
    {
        m_state.m_inputAllowed = g_Prefs.m_showValidMoves;
        ESide turn = m_state.GetTurn();
        if (turn == SIDE_BLACK)
        {
            if (m_blackPlayer->HasMove())
            {
                Move move = m_blackPlayer->GetMove(m_state.GetBoard(), m_rules);
                if (!m_rules.ValidateMove(m_state.GetBoard(), move))
                {
                    m_blackPlayer->SetActive(false);
                    m_blackPlayer->SetActive(true);
                    ShowInvalidMoveTip(move);
                }
                else
                {
                    if (m_blackPlayer->IsHumanPlayer())
                        m_state.m_humanHasMoved = true;
                    ExecuteMove(move);
                    if (m_state.IsActive())
                    {
                        m_whitePlayer->SetActive(false);
                        m_blackPlayer->SetActive(false);
                    }
                    m_tip->Hide();
                }
            }
        }
        else if (turn == SIDE_WHITE)
        {
            if (m_whitePlayer->HasMove())
            {
                Move move = m_whitePlayer->GetMove(m_state.GetBoard(), m_rules);
                if (!m_rules.ValidateMove(m_state.GetBoard(), move))
                {
                    m_whitePlayer->SetActive(false);
                    m_whitePlayer->SetActive(true);
                    ShowInvalidMoveTip(move);
                }
                else
                {
                    if (m_whitePlayer->IsHumanPlayer())
                        m_state.m_humanHasMoved = true;
                    ExecuteMove(move);
                    if (m_state.IsActive())
                    {
                        m_whitePlayer->SetActive(false);
                        m_blackPlayer->SetActive(false);
                    }
                    m_tip->Hide();
                }
            }
        }
    }

    if (m_animationEvents.GetSize() == 0)
    {
        Move lastMove;
        lastMove.moveType = 0;
        lastMove.fromX = -1;
        lastMove.fromY = -1;
        lastMove.toX = -1;
        lastMove.toY = -1;
        if (g_Prefs.m_showLastMove && m_state.GetTurn() > 0 && m_moves.GetSize() > 0)
            lastMove = m_moves.Top();
        if (m_state.IsActive())
        {
            ESide turn = m_state.GetTurn();
            if (turn == SIDE_BLACK)
            {
                m_whitePlayer->SetActive(false);
                m_blackPlayer->SetActive(true);
            }
            else if (turn == SIDE_WHITE)
            {
                m_whitePlayer->SetActive(true);
                m_blackPlayer->SetActive(false);
            }
        }
        if (m_whitePlayer->OnFrameMove(m_rules, m_state, lastMove))
            changed = true;
        if (m_blackPlayer->OnFrameMove(m_rules, m_state, lastMove))
            changed = true;
    }

    const Board& board = m_state.GetBoard();
    if (board.m_capturedCount > 0)
    {
        CDXUTTimer* timer = DXUTGetGlobalTimer();
        double now = timer->GetAbsoluteTime();
        for (int i = 0; i < board.m_capturedCount; ++i)
        {
            const IPiece* piece = board.m_captured[i];
            if (piece && now - piece->m_captureTime < 0.5)
                return true;
        }
    }
    return changed;
}

// FUNCTION: CHESS 0x0104e024
Game::Game(Tip& tip, Button* button1, Button* button2, Button* button3)
    : m_whitePlayer(0), m_blackPlayer(0), m_tip(&tip)
{
    m_resumedDefaultSave = false;
    m_buttons[0] = button1;
    m_buttons[1] = button2;
    m_buttons[2] = button3;
    m_checkmateWinTime = 0.0f;
    m_checkmateLoseTime = 0.0f;
    m_gameOverTime = 0.0f;
    m_restartPending = false;
    m_gameOverPending = false;
    m_playMoveSound = false;
    m_playCheckSound = false;
    m_playCheckmateWinSound = false;
    m_playCheckmateLoseSound = false;
    m_forceEventEnd = false;
    m_playPieceTakenSound = false;
    m_hasAnimation = false;
    for (int i = 0; i < 11; ++i)
        m_sounds[i] = 0;
    g_pGame = this;
    bool rtl = IsRTL();
    NewGHID = 1;
    if (rtl)
    {
        NewGCID = 2;
        ExitID = 0;
    }
    else
    {
        NewGCID = 0;
        ExitID = 2;
    }
}

// FUNCTION: CHESS 0x0104e190
Game::~Game()
{
    if (m_whitePlayer)
        m_whitePlayer->SetActive(false);
    if (m_blackPlayer)
        m_blackPlayer->SetActive(false);
    delete m_whitePlayer;
    delete m_blackPlayer;
    m_whitePlayer = 0;
    m_blackPlayer = 0;
    for (int i = 0; i < 11; ++i)
    {
        delete m_sounds[i];
        m_sounds[i] = 0;
    }
    g_pGame = 0;
}

bool Game::ResumeDefaultSave(const Str& fileName)
{
    m_resumedDefaultSave = LoadFromFile(fileName);
    return m_resumedDefaultSave;
}

void Game::DiscardDefaultSave()
{
    if (!m_resumedDefaultSave)
        return;
    Str fileName = GetAutoContinueFileName(false);
    if (fileName.length && DeleteFileW(fileName.text))
        m_resumedDefaultSave = false;
}
