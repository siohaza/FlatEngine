#include "move.h"

// FUNCTION: CHESS 0x0102b261
bool ScoredMove::IsValid() const
{
    return moveType != 0 && moveType != 1 && moveType != 2 && moveType != 3 && moveType != 4 && moveType != 5;
}

// FUNCTION: CHESS 0x0102d200
bool Move::IsValid() const
{
    return moveType != 0 && moveType != 1 && moveType != 2 && moveType != 3 && moveType != 4 && moveType != 5;
}

// FUNCTION: CHESS 0x0104f795
bool Move::operator==(const Move& other) const
{
    return moveType == other.moveType && fromX == other.fromX && fromY == other.fromY && toX == other.toX &&
           toY == other.toY;
}

// FUNCTION: CHESS 0x01051428
const Move& MoveArray::Top() const
{
    return GetAt(GetSize() - 1);
}

// FUNCTION: CHESS 0x01051435
void MoveArray::Pop()
{
    Remove(GetSize() - 1);
}

// FUNCTION: CHESS 0x01051440
Move& MoveArray::operator[](int index)
{
    return GetAt(index);
}

// FUNCTION: CHESS 0x010514e7
void MoveArray::Add(const Move& value)
{
    CGrowableArray<Move>::Add(value);
}

// FUNCTION: CHESS 0x010514ef
MoveArray::~MoveArray() {}

// FUNCTION: CHESS 0x01051538
MoveArray::MoveArray(const MoveArray& other) : CGrowableArray<Move>()
{
    CGrowableArray<Move>::operator=(other);
}

int MoveArray::GetCount() const
{
    return CGrowableArray<Move>::GetSize();
}
