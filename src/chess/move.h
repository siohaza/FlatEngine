#pragma once
#include <stdlib.h>
#include <string.h>
#include <new>

template <class T> class CGrowableArray
{
  public:
    CGrowableArray() : m_pData(0), m_nSize(0), m_nAllocationCount(0) {}

    ~CGrowableArray()
    {
        SetSize(0);
    }

    CGrowableArray<T>& operator=(const CGrowableArray<T>& other)
    {
        if (this != &other)
        {
            SetSize(0);
            for (int i = 0; i < other.m_nSize; ++i)
                Add(other.m_pData[i]);
        }
        return *this;
    }

    int IndexOf(const T& value)
    {
        if (m_nSize <= 0)
            return -1;
        return IndexOf(value, 0, m_nSize);
    }

    int IndexOf(const T& value, int start, int count)
    {
        if (start < 0)
            return -1;
        if (start >= m_nSize)
            return -1;
        if (count < 0)
            return -1;
        int stop = start + count;
        if (stop > m_nSize || start >= stop)
            return -1;
        for (int i = start; i < stop; ++i)
        {
            if (memcmp(&m_pData[i], &value, sizeof(T)) == 0)
                return i;
        }
        return -1;
    }

    long Remove(int index)
    {
        if (index < 0 || index >= m_nSize)
            return 0x80070057;
        memmove(&m_pData[index], &m_pData[index + 1], (m_nSize - index) * sizeof(T) - sizeof(T));
        --m_nSize;
        return 0;
    }

    long SetSize(int newSize);
    long Add(const T& value);
    long SetAt(int index, const T& value);

    int GetSize() const
    {
        return m_nSize;
    }
    T* GetData() const
    {
        return m_pData;
    }
    T& GetAt(int index)
    {
        return m_pData[index];
    }
    const T& GetAt(int index) const
    {
        return m_pData[index];
    }

  protected:
    long SetSizeInternal(int newSize);

    T* m_pData;
    int m_nSize;
    int m_nAllocationCount;
};

struct Move
{
    Move() : moveType(0), fromX(-1), fromY(-1), toX(-1), toY(-1) {}

    int moveType;
    int fromX;
    int fromY;
    int toX;
    int toY;

    bool IsValid() const;
    bool operator==(const Move& other) const;
};

class MoveArray : public CGrowableArray<Move>
{
  public:
    MoveArray() {}
    MoveArray(const MoveArray& other);
    ~MoveArray();

    void Add(const Move& value);
    void Clear()
    {
        SetSize(0);
    }
    void Pop();
    const Move& Top() const;
    Move& operator[](int index);
    int GetCount() const;
};

template <class T> long CGrowableArray<T>::SetSizeInternal(int newSize)
{
    if (newSize < 0)
        return 0x80070057;
    if (newSize == 0)
    {
        if (m_pData)
        {
            free(m_pData);
            m_pData = 0;
        }
        m_nAllocationCount = 0;
        m_nSize = 0;
    }
    else
    {
        T* oldData = m_pData;
        if (!m_pData || newSize > m_nAllocationCount)
        {
            int allocationCount = m_nAllocationCount;
            if (allocationCount < 0x100000)
            {
                int grow;
                if (allocationCount == 0)
                    grow = 16;
                else
                    grow = allocationCount;
                int newAllocationCount = grow + allocationCount;
                if (newSize <= newAllocationCount)
                    newSize = newAllocationCount;
                T* resized = static_cast<T*>(realloc(oldData, newSize * sizeof(T)));
                if (resized)
                {
                    m_pData = resized;
                    m_nAllocationCount = newSize;
                }
                else
                {
                    return 0x8007000e;
                }
            }
            else
            {
                return 0x8007000e;
            }
        }
    }
    return 0;
}

template <class T> long CGrowableArray<T>::SetSize(int newSize)
{
    int oldSize = m_nSize;
    if (newSize < oldSize)
    {
        for (int i = newSize; i < oldSize; ++i)
            m_pData[i].~T();
    }
    long result = SetSizeInternal(newSize);
    if (oldSize < newSize)
    {
        for (int i = oldSize; i < newSize; ++i)
            new (&m_pData[i]) T;
    }
    return result;
}

template <class T> long CGrowableArray<T>::SetAt(int index, const T& value)
{
    if (index < 0 || index >= m_nSize)
        return 0x80070057;
    m_pData[index] = value;
    return 0;
}

template <class T> long CGrowableArray<T>::Add(const T& value)
{
    long result = SetSizeInternal(m_nSize + 1);
    if (result >= 0)
    {
        new (&m_pData[m_nSize]) T;
        m_pData[m_nSize] = value;
        ++m_nSize;
        return 0;
    }
    return result;
}

struct ScoredMove
{
    int from;
    int to;
    int moveType;
    int score;

    bool IsValid() const;
};
