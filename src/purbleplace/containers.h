#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#pragma intrinsic(wcslen, wcscmp)

void __stdcall CheckAllocation(const void* memory);

template <class T> class Array
{
  public:
    Array(unsigned int growth = 16) throw();
    ~Array() throw();
    unsigned int Add(T item);
    void Push(T item);
    void Remove(unsigned int index);
    unsigned int Find(const T item);
    bool FindRemove(const T item);
    void Reserve(unsigned int capacity);
    void SetAt(unsigned int index, const T item);
    void FreeExtra();
    void RemoveAll()
    {
        count = 0;
    }
    void Insert(unsigned int index, const T item);

    unsigned int count;
    unsigned int capacity;
    unsigned int growth;
    T* data;
};

template <class T> class SortedListW
{
  public:
    SortedListW(unsigned int capacity = 16);
    ~SortedListW() throw()
    {
        RemoveAll(true);
    }
    void RemoveAll(bool release) throw();
    T At(const wchar_t* key) const;
    bool Contains(const wchar_t* key) const;
    bool TryGet(const wchar_t* key, T* value) const;
    void Add(const wchar_t* key, T value);

    wchar_t** keys;
    T* values;
    unsigned int count;
    unsigned int capacity;

  private:
    int BinSearch(const wchar_t* key, int first, int end) const;
};

template <class T> class SortedListI
{
  public:
#ifdef MAHJONG_TARGET
    SortedListI(int capacity = 16);
    ~SortedListI() throw()
    {
        RemoveAll(true);
    }
    void RemoveAll(bool release) throw();
    void Add(int key, const T* value);
    void Remove(int key);
    T At(int key) const;
    bool Contains(int key) const;
#endif
    bool TryGet(int key, T* value) const;
    int* keys;
    T* values;
    int count;
    int capacity;

  private:
    int BinSearch(int key, int first, int end) const;
};

template <class T> Array<T>::Array(unsigned int growth) throw() : count(0), capacity(0), growth(growth), data(0) {}

template <class T> Array<T>::~Array() throw()
{
    if (data)
        free(data);
}

template <class T> void Array<T>::FreeExtra()
{
    unsigned int newCapacity = count;
    capacity = newCapacity;
    if (!newCapacity)
    {
        free(data);
        data = 0;
    }
    else
    {
        T* resized = static_cast<T*>(realloc(data, newCapacity * sizeof(T)));
        if (!resized)
            CheckAllocation(0);
        data = resized;
    }
}

template <class T> unsigned int Array<T>::Find(const T item)
{
    unsigned int result = 0;
    if (count > 0)
    {
        const T* current = data;
        do
        {
            if (*current == item)
                return result;
            ++result;
            ++current;
        } while (result < count);
    }
    return static_cast<unsigned int>(-1);
}

template <class T> bool Array<T>::FindRemove(const T item)
{
    unsigned int index = Find(item);
    if (index == static_cast<unsigned int>(-1))
        return false;
    Remove(index);
    return true;
}

template <class T> void Array<T>::Reserve(unsigned int newCapacity)
{
    if (newCapacity > capacity)
    {
        capacity = newCapacity;
        T* resized = static_cast<T*>(realloc(data, newCapacity * sizeof(T)));
        if (!resized)
            CheckAllocation(0);
        data = resized;
    }
}

template <class T> void Array<T>::SetAt(unsigned int index, const T item)
{
    if (index >= count)
    {
        Reserve(index + 1);
        count = index + 1;
    }
    data[index] = item;
}

template <class T> void Array<T>::Insert(unsigned int index, const T item)
{
    if (++count > capacity)
    {
        capacity += growth;
        T* resized = static_cast<T*>(realloc(data, capacity * sizeof(T)));
        if (!resized)
        {
            CheckAllocation(resized);
            return;
        }
        data = resized;
    }
    for (unsigned int i = count - 1; i > index; --i)
        data[i] = data[i - 1];
    data[index] = item;
}

template <class T> void Array<T>::Remove(unsigned int index)
{
    for (unsigned int i = index; i < count - 1; ++i)
        data[i] = data[i + 1];
    --count;
}

template <class T> void Array<T>::Push(T item)
{
    Add(item);
}

template <class T> unsigned int Array<T>::Add(T item)
{
    if (++count > capacity)
    {
        capacity += growth;
        T* resized = static_cast<T*>(realloc(data, capacity * sizeof(T)));
        if (!resized)
        {
            CheckAllocation(resized);
            return -1;
        }
        data = resized;
    }
    data[count - 1] = item;
    return count - 1;
}

template <class T> SortedListW<T>::SortedListW(unsigned int size)
{
    if (size < 4)
        size = 0;
    else if (size > 0x3fffffff)
        size = 0x3fffffff;
    keys = static_cast<wchar_t**>(malloc(size * sizeof(wchar_t*)));
    values = static_cast<T*>(malloc(size * sizeof(T)));
    count = 0;
    capacity = size;
}

template <class T> void SortedListW<T>::RemoveAll(bool release) throw()
{
    for (unsigned int i = 0; i < count; ++i)
        free(keys[i]);
    count = 0;
    if (release)
    {
        capacity = 0;
        free(keys);
        free(values);
        keys = 0;
        values = 0;
    }
}

template <class T> int SortedListW<T>::BinSearch(const wchar_t* key, int first, int end) const
{
    int span = end - first;
    if (!span)
        return ~first;
    int middle = first + span / 2;
    if (!_wcsicmp(keys[middle], key))
        return middle;
    if (_wcsicmp(keys[middle], key) < 0)
        return BinSearch(key, first, middle);
    return BinSearch(key, middle + 1, end);
}

template <class T> T SortedListW<T>::At(const wchar_t* key) const
{
    return values[BinSearch(key, 0, count)];
}

template <class T> bool SortedListW<T>::Contains(const wchar_t* key) const
{
    return BinSearch(key, 0, count) >= 0;
}

template <class T> void SortedListW<T>::Add(const wchar_t* key, T value)
{
    int found = BinSearch(key, 0, count);
    unsigned int index = ~found;
    if (count + 1 >= capacity)
    {
        if (!capacity)
            capacity = 2;
        wchar_t** newKeys = static_cast<wchar_t**>(malloc(sizeof(*keys) * 2 * capacity));
        T* newValues = static_cast<T*>(malloc(sizeof(T) * 2 * capacity));
        if (!newValues || !newKeys)
        {
            CheckAllocation(newValues);
            CheckAllocation(newKeys);
            return;
        }
        memcpy(newKeys, keys, sizeof(*keys) * count);
        memcpy(newValues, values, sizeof(T) * count);
        free(keys);
        free(values);
        keys = newKeys;
        capacity *= 2;
        values = newValues;
    }
    for (unsigned int i = count; --i >= index && i < count;)
    {
        keys[i + 1] = keys[i];
        values[i + 1] = values[i];
    }
    ++count;
    unsigned int length = static_cast<unsigned int>(wcslen(key));
    keys[index] = static_cast<wchar_t*>(malloc(4 * length + 4));
    if (keys[index])
        wcscpy_s(keys[index], length + 1, key);
    else
        CheckAllocation(keys[index]);
    values[index] = value;
}

#ifdef MAHJONG_TARGET
template <class T> SortedListI<T>::SortedListI(int size)
{
    if (size < 4)
        size = 0;
    else if (size > 0x3fffffff)
        size = 0x3fffffff;
    keys = static_cast<int*>(malloc(size * sizeof(int)));
    values = static_cast<T*>(malloc(size * sizeof(T)));
    count = 0;
    capacity = size;
}

template <class T> void SortedListI<T>::RemoveAll(bool release) throw()
{
    count = 0;
    if (release)
    {
        capacity = 0;
        free(keys);
        free(values);
        keys = 0;
        values = 0;
    }
}

template <class T> int SortedListI<T>::BinSearch(int key, int first, int end) const
{
    int span = end - first;
    if (!span)
        return ~first;
    int middle = first + span / 2;
    if (keys[middle] == key)
        return middle;
    if (keys[middle] < key)
        return BinSearch(key, first, middle);
    return BinSearch(key, middle + 1, end);
}

template <class T> void SortedListI<T>::Add(int key, const T* value)
{
    if (!value)
        return;
    int countBefore = count;
    int found = BinSearch(key, 0, countBefore);
    unsigned int index = ~static_cast<unsigned int>(found);
    if (static_cast<unsigned int>((countBefore + 1)) >= static_cast<unsigned int>(capacity))
    {
        if (!capacity)
            capacity = 2;
        int* newKeys = static_cast<int*>(malloc(sizeof(int) * 2 * capacity));
        T* newValues = static_cast<T*>(malloc(sizeof(T) * 2 * capacity));
        if (!newValues || !newKeys)
        {
            CheckAllocation(newValues);
            CheckAllocation(newKeys);
            return;
        }
        memcpy(newKeys, keys, sizeof(int) * count);
        memcpy(newValues, values, sizeof(T) * count);
        free(keys);
        free(values);
        keys = newKeys;
        capacity *= 2;
        values = newValues;
    }
    for (unsigned int i = count; --i >= index && i < static_cast<unsigned int>(count);)
    {
        keys[i + 1] = keys[i];
        values[i + 1] = values[i];
    }
    ++count;
    keys[index] = key;
    values[index] = *value;
}

template <class T> void SortedListI<T>::Remove(int key)
{
    int index = BinSearch(key, 0, count);
    if (index < 0)
        return;
    for (int i = index; i < count - 1; ++i)
    {
        keys[i] = keys[i + 1];
        values[i] = values[i + 1];
    }
    --count;
}

template <class T> T SortedListI<T>::At(int key) const
{
    return values[BinSearch(key, 0, count)];
}

template <class T> bool SortedListI<T>::Contains(int key) const
{
    return BinSearch(key, 0, count) >= 0;
}

template <class T> bool SortedListI<T>::TryGet(int key, T* value) const
{
    int index = BinSearch(key, 0, count);
    if (index < 0)
        return false;
    *value = values[index];
    return true;
}

#endif

template <class T> bool SortedListW<T>::TryGet(const wchar_t* key, T* value) const
{
    int index = BinSearch(key, 0, count);
    if (index < 0)
        return false;
    *value = values[index];
    return true;
}
