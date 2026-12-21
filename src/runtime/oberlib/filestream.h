#pragma once
#include <windows.h>
#include <objidl.h>

// VTABLE: MINESWEEPER 0x010133e8
class FileMgrStream : public IStream
{
  public:
    FileMgrStream();
    static IStream* FromMemory(const void* data, unsigned int size);
    virtual bool Open(const wchar_t* fileName, bool keepResource);
    virtual ~FileMgrStream();

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** object);
    ULONG STDMETHODCALLTYPE AddRef();
    ULONG STDMETHODCALLTYPE Release();
    HRESULT STDMETHODCALLTYPE Read(void* buffer, ULONG count, ULONG* readCount);
    HRESULT STDMETHODCALLTYPE Write(const void* buffer, ULONG count, ULONG* writtenCount);
    HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER move, DWORD origin, ULARGE_INTEGER* newPosition);
    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER newSize);
    HRESULT STDMETHODCALLTYPE CopyTo(IStream* stream, ULARGE_INTEGER count, ULARGE_INTEGER* readCount,
                                     ULARGE_INTEGER* writtenCount);
    HRESULT STDMETHODCALLTYPE Commit(DWORD flags);
    HRESULT STDMETHODCALLTYPE Revert();
    HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER offset, ULARGE_INTEGER count, DWORD type);
    HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER offset, ULARGE_INTEGER count, DWORD type);
    HRESULT STDMETHODCALLTYPE Stat(STATSTG* stat, DWORD flags);
    HRESULT STDMETHODCALLTYPE Clone(IStream** stream);

    unsigned char* buffer;
    unsigned int size;
    unsigned int position;
    LONG refCount;
    bool ownsBuffer;
};
