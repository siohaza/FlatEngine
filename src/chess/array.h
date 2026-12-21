#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

void __stdcall CheckAllocation(const void* memory);

template <class T> class Array
{
  public:
    Array(unsigned int growth = 16) throw();
    ~Array() throw();
    unsigned int Add(T item);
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
            if (!(*current != item))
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
