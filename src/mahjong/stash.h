#pragma once
#include <wchar.h>
#include "../purbleplace/containers.h"

// VTABLE: MAHJONG 0x01008254
class Stash
{
  public:
    struct Buffer
    {
        Buffer() : size(0), data(0) {}
        unsigned int size;
        char* data;
    };

    Stash();
    virtual ~Stash();
    virtual void Cleanup();
    virtual bool LoadFile(const wchar_t* fileName, unsigned long csidl);
    virtual bool SaveFile(const wchar_t* fileName, unsigned long csidl, bool backup);
    virtual bool RemoveFile(const wchar_t* fileName, unsigned long csidl);
    virtual bool FileExists(const wchar_t* fileName, unsigned long csidl);

    bool GetBuffer(unsigned int id, unsigned int* size, char** data);
    bool SetBuffer(unsigned int id, unsigned int size, char* data);

    Array<Buffer*> buffers;
};
