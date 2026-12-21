#include "pgnparser.h"
#include "array.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

struct RichGameHeader
{
    unsigned int magic;
    unsigned int version;
    unsigned int size;
    unsigned int headerReserved0;
    unsigned int headerReserved1;
    unsigned int dataCount;
    unsigned int constants[4];
    wchar_t whiteName[0x400];
    wchar_t blackName[0x400];
    wchar_t eventName[0x400];
    wchar_t siteName[0x400];
};
typedef char RichGameHeaderSizeCheck[sizeof(RichGameHeader) == 0x2028 ? 1 : -1];

PGNParser::PGNParser() : m_index(0), m_whiteHuman(false), m_blackHuman(false), m_difficulty(0) {}

int PGNParser::GetMoveCount() const
{
    return m_tokens.GetSize();
}

void PGNParser::ClearMoveList()
{
    m_tokens.SetSize(0);
}

// FUNCTION: CHESS 0x01051559
bool PGNParser::ReadHeader(FILE* stream)
{
    bool result = false;
    if (fgetc(stream) == '[')
    {
        result = true;
        do
        {
            char destination[1024];
            memset(destination, 0, sizeof(destination));
            char source[2];
            source[1] = 0;
            for (;;)
            {
                source[0] = static_cast<char>(fgetc(stream));
                if (source[0] == ']')
                    break;
                strcat_s(destination, 0x400, source);
                if (source[0] == -1)
                    break;
            }
            fgetc(stream);
            if (!strncmp(destination, "White", 5))
            {
                char* quote = strchr(destination, '"');
                if (quote)
                    m_whiteHuman = strncmp(quote, "\"Computer\"", 10) != 0;
            }
            if (!strncmp(destination, "Black", 5))
            {
                char* quote = strchr(destination, '"');
                if (quote)
                    m_blackHuman = strncmp(quote, "\"Human\"", 7) == 0;
            }
            if (!strncmp(destination, "Difficulty", 10))
            {
                char* quote = strchr(destination, '"');
                if (quote)
                {
                    unsigned int level = quote[1] - '0';
                    if (level <= 9)
                        m_difficulty = level;
                }
            }
        } while (fgetc(stream) == '[');
    }
    return result;
}

// FUNCTION: CHESS 0x01051735
static bool ParseDestinationSquare(const wchar_t* text, int& index, int* toX, int* toY)
{
    wchar_t file = text[index];
    if (file < 'a' || file > 'h')
        return false;
    wchar_t rank = text[index + 1];
    if (rank < '1' || rank > '8')
        return false;
    *toX = file - 'a';
    *toY = 56 - rank;
    index += 2;
    return true;
}

EReadResult PGNParser::ParseMove(const wchar_t* text, EPieceType* pieceType, int* toX, int* toY, int* fromX, int* fromY,
                                 bool* castleKing, bool* castleQueen, bool* promotion, EPieceType* promotionPiece)
{
    *castleQueen = false;
    *castleKing = false;
    *promotion = false;
    *toX = -1;
    *toY = -1;
    *fromX = -1;
    *fromY = -1;
    int index = 1;
    switch (text[0])
    {
    case 'B':
        *pieceType = PIECE_BISHOP;
        break;
    case 'K':
    case 'O':
        *pieceType = PIECE_KING;
        break;
    case 'N':
        *pieceType = PIECE_KNIGHT;
        break;
    case 'P':
        *pieceType = PIECE_PAWN;
        break;
    case 'Q':
        *pieceType = PIECE_QUEEN;
        break;
    case 'R':
        *pieceType = PIECE_ROOK;
        break;
    default:
        index = 0;
        *pieceType = PIECE_PAWN;
        break;
    }

    if (text[0] == 'O')
    {
        if (text[1] != '-' || text[2] != 'O')
            return READ_ERROR;
        if (text[3] == '-')
        {
            if (text[4] != 'O')
                return READ_ERROR;
            *castleQueen = true;
        }
        else
        {
            *castleKing = true;
        }
    }
    else
    {
        const wchar_t* rest = &text[index];
        wchar_t first = *rest;
        bool parsedDestination = false;
        if (first == 'x')
        {
            ++index;
        }
        else if (first >= '1' && first <= '8')
        {
            ++index;
            *fromY = 56 - first;
            if (text[index] == 'x')
                ++index;
        }
        else if (first >= 'a' && first <= 'h')
        {
            parsedDestination = true;
            wchar_t second = rest[1];
            if (second >= '1' && second <= '8')
            {
                wchar_t third = text[index + 2];
                if (third == 'x')
                {
                    *fromX = first - 'a';
                    *fromY = 56 - second;
                    wchar_t destFile = text[index + 3];
                    if (destFile < 'a' || destFile > 'h')
                        return READ_ERROR;
                    wchar_t destRank = text[index + 4];
                    if (destRank < '1' || destRank > '8')
                        return READ_ERROR;
                    *toX = destFile - 'a';
                    *toY = 56 - destRank;
                    index += 5;
                }
                else if (third < 'a' || third > 'h')
                {
                    *toX = first - 'a';
                    *toY = 56 - second;
                    index += 2;
                }
                else
                {
                    *fromX = first - 'a';
                    *fromY = 56 - second;
                    if (third < 'a' || third > 'h')
                        return READ_ERROR;
                    wchar_t destRank = text[index + 3];
                    if (destRank < '1' || destRank > '8')
                        return READ_ERROR;
                    *toX = third - 'a';
                    *toY = 56 - destRank;
                    index += 4;
                }
            }
            else if (second == 'x')
            {
                *fromX = first - 'a';
                wchar_t destFile = text[index + 2];
                if (destFile < 'a' || destFile > 'h')
                    return READ_ERROR;
                wchar_t destRank = text[index + 3];
                if (destRank < '1' || destRank > '8')
                    return READ_ERROR;
                *toX = destFile - 'a';
                *toY = 56 - destRank;
                index += 4;
            }
            else
            {
                *fromX = first - 'a';
                wchar_t destFile = second;
                if (destFile < 'a' || destFile > 'h')
                    return READ_ERROR;
                wchar_t destRank = text[index + 2];
                if (destRank < '1' || destRank > '8')
                    return READ_ERROR;
                *toX = destFile - 'a';
                *toY = 56 - destRank;
                index += 3;
            }
        }
        if (!parsedDestination && !ParseDestinationSquare(text, index, toX, toY))
            return READ_ERROR;
    }

    const wchar_t* promo = &text[index];
    if (*promo == '=')
    {
        *promotion = true;
        switch (promo[1])
        {
        case 'B':
            *promotionPiece = PIECE_BISHOP;
            return READ_OK;
        case 'K':
        case 'N':
            *promotionPiece = PIECE_KNIGHT;
            return READ_OK;
        case 'Q':
            *promotionPiece = PIECE_QUEEN;
            return READ_OK;
        case 'R':
            *promotionPiece = PIECE_ROOK;
            return READ_OK;
        default:
            return READ_ERROR;
        }
    }
    return READ_OK;
}

// FUNCTION: CHESS 0x01051a61
bool PGNParser::ParseNextToken(FILE* stream, EReadResult* result)
{
    int ch;
    for (ch = fgetc(stream);;)
    {
        if (ch == -1 || ch == '{' || ch == ';' || ch == '%' || (ch >= 65 && ch <= 122))
            break;
        ch = fgetc(stream);
    }

    Str token;
    if (ch != -1)
    {
        if (ch == '%' || ch == ';')
        {
            while (true)
            {
                int next = fgetc(stream);
                if (next == -1 || next == 10)
                    break;
            }
            *result = READ_OK;
            return true;
        }
        if (ch == '{')
        {
            while (true)
            {
                int next = fgetc(stream);
                if (next == -1 || next == '}')
                    break;
            }
            *result = READ_OK;
            return true;
        }
        if ((ch < 'a' || ch > 'h') && ch != 'O' && ch != 'N' && ch != 'B' && ch != 'R' && ch != 'Q' && ch != 'K')
        {
            *result = READ_ERROR;
            return false;
        }
        int count = 1;
        token.Format(L"%c", static_cast<unsigned int>(ch));
        for (;;)
        {
            int next = fgetc(stream);
            if (next == -1 || next == ' ' || next == '\n' || next == '\t' || next == '!' || next == '?')
                break;
            char src[2];
            src[0] = static_cast<char>(next);
            src[1] = 0;
            wchar_t wide[2];
            mbtowc(wide, src, 1);
            wide[1] = 0;
            token += wide;
            if (++count > 7)
            {
                *result = READ_ERROR;
                return false;
            }
        }
        int remaining = 8 - count;
        do
        {
            token += L" ";
            --remaining;
        } while (remaining);
        m_tokens.Add(token);
        *result = READ_OK;
        return true;
    }
    *result = READ_OK;
    return false;
}

// FUNCTION: CHESS 0x01051bf1
EReadResult PGNParser::GetMoveParameters(EPieceType* pieceType, int* toX, int* toY, int* fromX, int* fromY,
                                         bool* castleKing, bool* castleQueen, bool* promotion,
                                         EPieceType* promotionPiece)
{
    if (m_index >= m_tokens.GetSize())
        return READ_OK;
    const wchar_t* text = m_tokens.GetAt(m_index).text;
    EReadResult result =
        ParseMove(text, pieceType, toX, toY, fromX, fromY, castleKing, castleQueen, promotion, promotionPiece);
    ++m_index;
    return result;
}

// FUNCTION: CHESS 0x01051c39
void PGNParser::AddMove(EMoveType moveType, int fromX, int fromY, int toX, int toY)
{
    const wchar_t* files[8] = {L"a", L"b", L"c", L"d", L"e", L"f", L"g", L"h"};
    const wchar_t* ranks[8] = {L"8", L"7", L"6", L"5", L"4", L"3", L"2", L"1"};
    Str text(L"");
    text += files[fromX];
    text += ranks[fromY];
    text += files[toX];
    text += ranks[toY];
    switch (moveType)
    {
    case MOVE_PROMOTE_KNIGHT:
        text += L"=K";
        break;
    case MOVE_PROMOTE_BISHOP:
        text += L"=B";
        break;
    case MOVE_PROMOTE_ROOK:
        text += L"=R";
        break;
    case MOVE_PROMOTE_QUEEN:
        text += L"=Q";
        break;
    default:
        break;
    }
    text += L" ";
    m_tokens.Add(text);
}

// FUNCTION: CHESS 0x01051d63
bool PGNParser::WriteFile(const Str& fileName, const Array<unsigned char>* data, const wchar_t* whiteName,
                          const wchar_t* blackName, const wchar_t* eventName, const wchar_t* siteName)
{
    Str lines[9];
    lines[0] = L"[Event \"\"]\n";
    lines[1] = L"[Site \"\"]\n";
    lines[2] = L"[Date \"\"]\n";
    lines[3] = L"[Round \"\"]\n";
    Str whiteLine;
    whiteLine.Format(L"[White \"%s\"]\n", m_whiteHuman ? L"Human" : L"Computer");
    lines[4] = whiteLine;
    Str blackLine;
    blackLine.Format(L"[Black \"%s\"]\n", m_blackHuman ? L"Human" : L"Computer");
    lines[5] = blackLine;
    Str difficultyLine;
    difficultyLine.Format(L"[Difficulty \"%d\"]\n", m_difficulty);
    lines[6] = difficultyLine;
    lines[7] = L"[Result \"\"]\n";
    lines[8] = L"\n";

    FILE* stream = 0;
    _wfopen_s(&stream, fileName.text, L"wb");
    if (!stream)
        return false;

    RichGameHeader* header = static_cast<RichGameHeader*>(operator new(sizeof(RichGameHeader)));
    memset(header, 0, sizeof(*header));
    header->magic = 0x484D4752;
    header->version = 1;
    header->size = 8232;
    const unsigned int constants[4] = {0xE2856B15, 0x4C82A196, 0x5DC7A1BD, 0x89F93D27};
    memcpy(header->constants, constants, sizeof(constants));
    if (data)
    {
        header->headerReserved0 = 0;
        header->headerReserved1 = 0;
        header->dataCount = data->count;
    }
    if (whiteName)
        wcscpy_s(header->whiteName, 0x3FF, whiteName);
    if (blackName)
        wcscpy_s(header->blackName, 0x3FF, blackName);
    if (eventName)
        wcscpy_s(header->eventName, 0x3FF, eventName);
    if (siteName)
        wcscpy_s(header->siteName, 0x3FF, siteName);

    if (fwrite(header, 1, sizeof(*header), stream) != sizeof(*header) ||
        (data && fwrite(data->data, 1, data->count, stream) != data->count))
    {
        operator delete(header);
        fclose(stream);
        return false;
    }
    operator delete(header);
    fclose(stream);

    stream = 0;
    _wfopen_s(&stream, fileName.text, L"a");
    if (!stream)
        return false;
    for (int i = 0; i < 9; ++i)
        WriteLine(stream, lines[i].text);
    for (int i = 0; i < m_tokens.GetSize(); ++i)
        WriteLine(stream, m_tokens.GetAt(i).text);
    fclose(stream);
    return true;
}

// FUNCTION: CHESS 0x0105206e
EReadResult PGNParser::ParseFile(FILE* stream)
{
    m_index = 0;
    m_tokens.SetSize(0);
    m_whiteHuman = true;
    m_blackHuman = false;
    m_difficulty = 5;
    if (!ReadHeader(stream))
        return READ_ERROR;
    EReadResult result;
    while (ParseNextToken(stream, &result))
        ;
    return result;
}

// FUNCTION: CHESS 0x010520be
EReadResult PGNParser::ReadFile(const Str& fileName)
{
    FILE* stream = 0;
    _wfopen_s(&stream, fileName.text, L"rb");
    if (!stream)
        return READ_NO_FILE;
    RichGameHeader* header = static_cast<RichGameHeader*>(operator new(sizeof(RichGameHeader)));
    if (fread(header, 1, sizeof(*header), stream) != sizeof(*header) || header->magic != 0x484D4752 ||
        (header->size == 8240 &&
         (memmove(reinterpret_cast<unsigned char*>(header) + 12, reinterpret_cast<unsigned char*>(header) + 16, 0x2018),
          header->size = 8232, fseek(stream, 8, SEEK_CUR))) ||
        (header->size == 8232 && header->version != 1) ||
        (header->dataCount != 0 && fseek(stream, header->dataCount, SEEK_CUR)))
    {
        operator delete(header);
        fclose(stream);
        return READ_ERROR;
    }
    long offset = ftell(stream);
    operator delete(header);
    fclose(stream);
    stream = 0;
    _wfopen_s(&stream, fileName.text, L"r");
    if (!stream)
        return READ_NO_FILE;
    if (!offset || !fseek(stream, offset, SEEK_SET))
    {
        EReadResult result = ParseFile(stream);
        fclose(stream);
        return result;
    }
    fclose(stream);
    return READ_ERROR;
}

// FUNCTION: CHESS 0x0105220f
PGNParser::~PGNParser()
{
    m_tokens.SetSize(0);
    m_tokens.SetSize(0);
}
