#include "board.h"
#include "error.h"
#include "util.h"
#include "strings.h"
#include "serialxml.h"
#include "uiboardcanvas.h"
#include "uitile.h"
#include "../purbleplace/audio.h"
#include "../purbleplace/engine.h"
#include "../purbleplace/xmlnode.h"
#include <string.h>

// GLOBAL: MINESWEEPER 0x010068c8
extern const wchar_t invalidMineCount[] = L"Unexpected value returned from getAdjMineCount";

// GLOBAL: MINESWEEPER 0x010731b8
Game* Game::G;

// FUNCTION: MINESWEEPER 0x01015c28
TileAnimationInfo::TileAnimationInfo(int xPos, int yPos, float delayTime, bool fadeIn)
    : x(xPos), y(yPos), delay(delayTime), duration(0.15f), elapsed(0)
{
    if (fadeIn)
    {
        startAlpha = 0;
        endAlpha = 255;
    }
    else
    {
        startAlpha = 255;
        endAlpha = 0;
    }
}

// FUNCTION: MINESWEEPER 0x01015c6f
int __stdcall Board::GetMineableTileCount(int width, int height)
{
    return width * height - 9;
}

// FUNCTION: MINESWEEPER 0x01015d14
bool Board::UpdateTileAnimation(unsigned int index, float deltaTime, UIBoardCanvas* canvas)
{
    TileAnimationInfo* info = animations.data[index];
    if (info->delay > 0.0f)
    {
        info->delay -= deltaTime;
        return true;
    }
    if (info->delay < 0.0f)
    {
        deltaTime -= info->delay;
        info->delay = 0.0f;
    }
    UITile* tile = canvas->getTile(info->x, info->y);
    bool done = false;
    float elapsed = info->elapsed + deltaTime;
    info->elapsed = elapsed;
    int alpha;
    if (elapsed >= info->duration)
    {
        done = true;
        info->elapsed = info->duration;
        alpha = info->endAlpha;
        if (!alpha)
            tile->SetTopVisible(false);
    }
    else
    {
        float progress = elapsed / info->duration;
        alpha = static_cast<int>((1.0f - progress) * info->startAlpha + info->endAlpha * progress);
    }
    tile->SetTopAlpha(alpha);
    return !done;
}

// FUNCTION: MINESWEEPER 0x01015ddd
void Board::FinishAnimations(UIBoardCanvas* canvas)
{
    while (animations.count > 0)
    {
        TileAnimationInfo* info = animations.data[animations.count - 1];
        UITile* tile = canvas->getTile(info->x, info->y);
        tile->SetTopAlpha(info->endAlpha);
        if (!info->endAlpha)
            tile->SetTopVisible(false);
        if (animations.count > 0)
            --animations.count;
        delete info;
    }
    if (!Game::G->userPrefersKeyboard)
        g_pUserInterface->ProcessMouseMove(true);
    Game::G->canvas->Refresh(true);
}

// FUNCTION: MINESWEEPER 0x01015e65
void Board::StartAlphaAnimation(int x, int y, float delay, bool fadeIn)
{
    animations.Add(new TileAnimationInfo(x, y, delay, fadeIn));
}

// FUNCTION: MINESWEEPER 0x01015ea2
void Board::SetTileStatus(int x, int y, ETileStatus status)
{
    ETileStatus& tile = tiles->data[x]->data[y];
    if (tile != status)
    {
        tile = status;
        if (Game::G && Game::G->canvas)
            Game::G->canvas->getTile(x, y)->dirty = true;
    }
}

// FUNCTION: MINESWEEPER 0x01015ede
int Board::getSurroundingFlagCount(int x, int y)
{
    int count = 0;
    for (int i = x - 1; i <= x + 1; ++i)
    {
        for (int j = y - 1; j <= y + 1; ++j)
        {
            if (i >= 0 && i < width && j >= 0 && j < height && (i != x || j != y) && tiles->data[i]->data[j] == Flagged)
                ++count;
        }
    }
    return count;
}

// FUNCTION: MINESWEEPER 0x01015f4a
bool Board::validateSurroundingFlags(int x, int y)
{
    bool valid = true;
    for (int i = x - 1; valid && i <= x + 1; ++i)
    {
        for (int j = y - 1; valid && j <= y + 1; ++j)
        {
            if (i >= 0 && i < width && j >= 0 && j < height && (i != x || j != y) &&
                tiles->data[i]->data[j] == Flagged && !mines->data[i]->data[j])
                valid = false;
        }
    }
    return valid;
}

// FUNCTION: MINESWEEPER 0x01015fe2
int Board::getAdjMineCount(int x, int y)
{
    int count = 0;
    for (int dx = -1; dx < 2; ++dx)
    {
        int i = x + dx;
        if (i < 0 || i >= width)
            continue;
        for (int dy = -1; dy < 2; ++dy)
        {
            int j = y + dy;
            if (j >= 0 && j < height && (dx || dy) && mines->data[i]->data[j])
                ++count;
        }
    }
    return count;
}

// FUNCTION: MINESWEEPER 0x01016045
int Board::GetNumTilesActuallyPlayed()
{
    int count = 0;
    for (int x = 0; x < width; ++x)
    {
        for (int y = 0; y < height; ++y)
        {
            ETileStatus status = tiles->data[x]->data[y];
            if (status != Covered && status != Flagged && status != Question)
                ++count;
        }
    }
    return count;
}

// FUNCTION: MINESWEEPER 0x0101609a
bool Board::Validate()
{
    if (difficulty < Beginner || difficulty > Custom)
        return false;
    if (difficulty != Custom)
    {
        int expectedWidth = EDifficultyToWidth(difficulty);
        int expectedHeight = EDifficultyToHeight(difficulty);
        int expectedMines = EDifficultyToMineCount(difficulty);
        if (expectedWidth != width || expectedHeight != height || expectedMines != mineCount)
            return false;
    }
    if (width <= 0 || height <= 0 || !tiles || !mines)
        return false;
    if (width != tiles->count)
        return false;
    for (int x = 0; x < width; ++x)
        if (height != tiles->data[x]->count)
            return false;
    if (width != mines->count)
        return false;
    for (int x = 0; x < width; ++x)
        if (height != mines->data[x]->count)
            return false;
    return true;
}

// FUNCTION: MINESWEEPER 0x0101613d
void Board::Update(float deltaTime, UIBoardCanvas* canvas)
{
    int initialCount = animations.count;
    unsigned int index = 0;
    if (animations.count > 0)
    {
        do
        {
            if (UpdateTileAnimation(index, deltaTime, canvas))
            {
                ++index;
            }
            else
            {
                TileAnimationInfo* info = animations.data[index];
                animations.Remove(index);
                delete info;
            }
        } while (index < animations.count);
    }
    if (initialCount > 0 && !animations.count && !Game::G->userPrefersKeyboard)
        g_pUserInterface->ProcessMouseMove(true);
}

// FUNCTION: MINESWEEPER 0x010161b8
void Board::ToggleFlag(int x, int y)
{
    switch (tiles->data[x]->data[y])
    {
    case Covered:
        SetTileStatus(x, y, Flagged);
        ++flagCount;
        break;
    case Flagged:
        --flagCount;
        if (!Game::G || Game::G->questionMarksEnabled)
            SetTileStatus(x, y, Question);
        else
            SetTileStatus(x, y, Covered);
        break;
    case Question:
        SetTileStatus(x, y, Covered);
        break;
    default:
        return;
    }
    if (Game::G)
        Game::G->boardChanged = true;
}

// FUNCTION: MINESWEEPER 0x0101621f
void Board::freeRes()
{
    if (tiles)
    {
        for (unsigned int x = 0; x < tiles->count; ++x)
        {
            delete tiles->data[x];
            tiles->data[x] = 0;
        }
        delete tiles;
        tiles = 0;
    }
    if (mines)
    {
        for (unsigned int x = 0; x < mines->count; ++x)
        {
            delete mines->data[x];
            mines->data[x] = 0;
        }
        delete mines;
        mines = 0;
    }
    for (unsigned int i = 0; i < animations.count; ++i)
    {
        delete animations.data[i];
        animations.data[i] = 0;
    }
    animations.count = 0;
}

// FUNCTION: MINESWEEPER 0x010162d4
void Board::initTiles()
{
    if (tiles && mines)
        freeRes();
    tiles = new Array<Array<ETileStatus>*>(16);
    for (int x = 0; x < width; ++x)
    {
        tiles->Add(new Array<ETileStatus>(16));
        for (int y = 0; y < height; ++y)
            tiles->data[x]->Add(Covered);
    }
    mines = new Array<Array<bool>*>(16);
    for (int x = 0; x < width; ++x)
    {
        mines->Add(new Array<bool>(16));
        for (int y = 0; y < height; ++y)
            mines->data[x]->Add(false);
    }
}

// FUNCTION: MINESWEEPER 0x010163be
void Board::placeMines(int firstX, int firstY)
{
    unsigned int oldSeed = GetRandomSeed();
    SetRandomSeed(randSeed);
    Array<int>* candidates = new Array<int>(16);
    for (int i = 0; i < width * height; ++i)
    {
        int col = i % width;
        int row = i / width;
        int dx = col - firstX;
        int dy = row - firstY;
        if (dx * (dx >= 0 ? 1 : -1) > 1 || dy * (dy >= 0 ? 1 : -1) > 1)
            candidates->Add(i);
    }
    Array<int>* chosen = new Array<int>(mineCount);
    while (chosen->count != static_cast<unsigned int>(mineCount) && candidates->count > 0)
    {
        unsigned int index = GetRandom(0, candidates->count - 1);
        chosen->Add(candidates->data[index]);
        candidates->Remove(index);
    }
    for (unsigned int i = 0; i < chosen->count; ++i)
    {
        int index = chosen->data[i];
        int col = index % width;
        int row = index / width;
        mines->data[col]->data[row] = true;
    }
    delete chosen;
    delete candidates;
    SetRandomSeed(oldSeed);
}

// FUNCTION: MINESWEEPER 0x010164ed
ETileStatus Board::attemptRevealStatus(int x, int y)
{
    ETileStatus status = tiles->data[x]->data[y];
    if (status != Covered && status != Question)
        return status;

    ++revealedCount;
    const int adjacent = getAdjMineCount(x, y);
    status = Empty;
    switch (adjacent)
    {
    case 0:
        break;
    case 1:
        status = OneMine;
        break;
    case 2:
        status = TwoMines;
        break;
    case 3:
        status = ThreeMines;
        break;
    case 4:
        status = FourMines;
        break;
    case 5:
        status = FiveMines;
        break;
    case 6:
        status = SixMines;
        break;
    case 7:
        status = SevenMines;
        break;
    case 8:
        status = EightMines;
        break;
    default:
        StrErr(Str(invalidMineCount), true);
    }
    SetTileStatus(x, y, status);
    return status;
}

// FUNCTION: MINESWEEPER 0x010165a5
void Board::ResetBoard()
{
    timeElapsed = 0.0f;
    mineCount = 0;
    height = 0;
    width = 0;
    difficulty = static_cast<EDifficulty>(0);
    flagCount = 0;
    revealedCount = 0;
    revealsAttempted = 0;
    firstClickX = 0;
    firstClickY = 0;
    randSeed = 0;
    freeRes();
}

// FUNCTION: MINESWEEPER 0x010165cf
Board::~Board()
{
    freeRes();
}

// FUNCTION: MINESWEEPER 0x010165fd
void Board::ToXML(SerialXML* xml)
{
    xml->WriteStartTag(strBoard, true);
    xml->ToXML(3, strSaveversion_0);
    xml->ToXML(mineCount, strMines);
    xml->ToXML(height, strHeight_0);
    xml->ToXML(width, strWidth_0);
    xml->ToXML(static_cast<int>(difficulty), strDifficulty);
    xml->ToXML(timeElapsed, strTimeelapsed);
    xml->ToXML(flagCount, strFlagsplaced);
    xml->ToXML(revealedCount, strRevealedsquare);
    xml->ToXML(revealsAttempted, strRevealsattempt);
    xml->ToXML(firstClickX, strFirstxclickpos);
    xml->ToXML(firstClickY, strFirstyclickpos);
    xml->ToXML(static_cast<int>(randSeed), strRandseed);
    xml->ToXML(tiles, strBoardtiles);
    xml->ToXML(mines, strBoardmines);
    xml->WriteEndTag(strBoard, true);
}

// FUNCTION: MINESWEEPER 0x0101675e
bool Board::FromXML(SerialXML* xml, const XmlNode* node)
{
    unsigned int difficultyValue = 0;
    if (!xml->FromXML(mineCount, node->XPathElementSearchSingle((Str(strSlash) + Str(strMines)).text)))
        return false;
    if (!xml->FromXML(height, node->XPathElementSearchSingle((Str(strSlash) + Str(strHeight_0)).text)))
        return false;
    if (!xml->FromXML(width, node->XPathElementSearchSingle((Str(strSlash) + Str(strWidth_0)).text)))
        return false;
    if (!xml->FromXML(difficultyValue, node->XPathElementSearchSingle((Str(strSlash) + Str(strDifficulty)).text)))
        return false;
    difficulty = static_cast<EDifficulty>(difficultyValue);
    if (!xml->FromXML(timeElapsed, node->XPathElementSearchSingle((Str(strSlash) + Str(strTimeelapsed)).text)))
        return false;
    if (!xml->FromXML(flagCount, node->XPathElementSearchSingle((Str(strSlash) + Str(strFlagsplaced)).text)))
        return false;
    if (!xml->FromXML(revealedCount, node->XPathElementSearchSingle((Str(strSlash) + Str(strRevealedsquare)).text)))
        return false;
    if (!xml->FromXML(revealsAttempted, node->XPathElementSearchSingle((Str(strSlash) + Str(strRevealsattempt)).text)))
        return false;
    if (!xml->FromXML(firstClickX, node->XPathElementSearchSingle((Str(strSlash) + Str(strFirstxclickpos)).text)))
        return false;
    if (!xml->FromXML(firstClickY, node->XPathElementSearchSingle((Str(strSlash) + Str(strFirstyclickpos)).text)))
        return false;
    if (!xml->FromXML(randSeed, node->XPathElementSearchSingle((Str(strSlash) + Str(strRandseed)).text)))
        return false;
    if (!xml->FromXML(tiles, node->XPathElementSearchSingle((Str(strSlash) + Str(strBoardtiles)).text)))
        return false;
    if (!xml->FromXML(mines, node->XPathElementSearchSingle((Str(strSlash) + Str(strBoardmines)).text)))
        return false;
    return true;
}

// FUNCTION: MINESWEEPER 0x01016d22
int Board::revealAt(int x, int y, int depth, int originX, int originY, int count)
{
    if (depth > width * height + 1)
        return count;
    ETileStatus oldStatus = tiles->data[x]->data[y];
    ETileStatus status = attemptRevealStatus(x, y);
    if (!mines->data[x]->data[y] && oldStatus != status)
        ++count;
    if (oldStatus == status)
        return count;
    if (Game::G && Game::G->canvas && status != Covered && status != Flagged && status != Question)
    {
        if (Game::G->canSetAnimations)
        {
            int dx = x - originX;
            int dy = y - originY;
            int distance = dx * dx + dy * dy;
            if (distance >= 4)
            {
                float delay = static_cast<float>(static_cast<double>(distance) / 10.0 * 0.01);
                StartAlphaAnimation(x, y, delay, false);
            }
            else
            {
                Game::G->canvas->getTile(x, y)->SetTopVisible(false);
            }
        }
        else
        {
            Game::G->canvas->getTile(x, y)->SetTopVisible(false);
        }
    }
    if (status == Empty)
    {
        if (x - 1 >= 0)
        {
            count = revealAt(x - 1, y, depth + 1, originX, originY, count);
            if (y - 1 >= 0)
                count = revealAt(x - 1, y - 1, depth + 1, originX, originY, count);
        }
        if (x + 1 < width)
        {
            count = revealAt(x + 1, y, depth + 1, originX, originY, count);
            if (y + 1 < height)
                count = revealAt(x + 1, y + 1, depth + 1, originX, originY, count);
        }
        if (y - 1 >= 0)
        {
            count = revealAt(x, y - 1, depth + 1, originX, originY, count);
            if (x + 1 < width)
                count = revealAt(x + 1, y - 1, depth + 1, originX, originY, count);
        }
        if (y + 1 < height)
        {
            count = revealAt(x, y + 1, depth + 1, originX, originY, count);
            if (x - 1 >= 0)
                count = revealAt(x - 1, y + 1, depth + 1, originX, originY, count);
        }
    }
    return count;
}

// FUNCTION: MINESWEEPER 0x01016f2b
int Board::AttemptReveal(int x, int y)
{
    int count = 0;
    ETileStatus status = tiles->data[x]->data[y];
    if (status == Covered || status == Question)
    {
        if (revealsAttempted == 0)
        {
            placeMines(x, y);
            count = revealAt(x, y, 0, x, y, 0);
            firstClickX = x;
            firstClickY = y;
        }
        else
        {
            if (mines->data[x]->data[y])
                count = 0;
            else
                count = revealAt(x, y, 0, x, y, 0);
        }
        ++revealsAttempted;
    }
    else if (Game::G && Game::G->soundEnabled)
    {
        GameAudio::PlaySoundProto(0, false, 0);
    }
    if (Game::G && Game::G->canvas && animations.count <= 0)
        Game::G->canvas->Refresh(true);
    return count;
}

// FUNCTION: MINESWEEPER 0x01016fde
int Board::AttemptSecondaryReveal(int x, int y, bool& first, bool& second)
{
    first = true;
    second = false;
    int count = 0;
    ETileStatus status = tiles->data[x]->data[y];
    if (static_cast<unsigned int>(status - OneMine) <= 7 && getSurroundingFlagCount(x, y) == status)
    {
        first = false;
        second = validateSurroundingFlags(x, y);
    }
    if (!first && second)
    {
        for (int i = x - 1; i <= x + 1; ++i)
        {
            for (int j = y - 1; j <= y + 1; ++j)
            {
                if (i >= 0 && i < width && j >= 0 && j < height && (i != x || j != y))
                    count = revealAt(i, j, 0, x, y, count);
            }
        }
    }
    return count;
}

// FUNCTION: MINESWEEPER 0x010170a5
Board::Board(EDifficulty difficultyValue, int widthValue, int heightValue, int totalMines, unsigned int seed,
             int firstX, int firstY, bool place)
    : animations(16)
{
    timeElapsed = 0.0f;
    difficulty = difficultyValue;
    mineCount = totalMines;
    height = heightValue;
    width = widthValue;
    randSeed = seed;
    firstClickX = firstX;
    flagCount = 0;
    revealedCount = 0;
    revealsAttempted = 0;
    tiles = 0;
    mines = 0;
    firstClickY = firstY;
    initTiles();
    if (firstClickX != -1 && firstClickY != -1)
    {
        if (place)
        {
            placeMines(firstClickX, firstClickY);
            ++revealsAttempted;
        }
        else
        {
            AttemptReveal(firstClickX, firstClickY);
        }
    }
    if (mineCount > width * height - 9)
    {
        StrErr(Str(strTooManyMinesFo), true);
        mineCount = width * height - 9;
    }
}
