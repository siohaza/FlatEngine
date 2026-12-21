#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

void __stdcall CheckAllocation(const void* memory);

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
    void Add(const wchar_t* key, const T value);

    wchar_t** keys;
    T* values;
    unsigned int count;
    unsigned int capacity;

  private:
    int BinSearch(const wchar_t* key, int first, int end) const;
};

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

template <class T> void SortedListW<T>::Add(const wchar_t* key, const T value)
{
    int found = BinSearch(key, 0, count);
    unsigned int index = ~found;
    if (count + 1 >= capacity)
    {
        if (!capacity)
            capacity = 2;
        wchar_t** newKeys = static_cast<wchar_t**>(malloc(sizeof(*keys) * 2 * capacity));
        T* newValues = static_cast<T*>(malloc(sizeof(T) * 2 * capacity));
        if (!newKeys || !newValues)
        {
            CheckAllocation(newKeys);
            CheckAllocation(newValues);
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

template <class T> bool SortedListW<T>::TryGet(const wchar_t* key, T* value) const
{
    int index = BinSearch(key, 0, count);
    if (index < 0)
        return false;
    *value = values[index];
    return true;
}
