#include "filestream.h"
#include "dialog.h"
#include <string.h>

FileMgrStream::FileMgrStream() : buffer(0), size(0), position(0), refCount(1), ownsBuffer(true) {}

FileMgrStream::~FileMgrStream()
{
    if (ownsBuffer && buffer)
        delete[] buffer;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::QueryInterface(REFIID iid, void** object)
{
    if (!object)
        return E_INVALIDARG;
    if (iid != __uuidof(IStream) && iid != __uuidof(IUnknown))
    {
        *object = 0;
        return E_NOINTERFACE;
    }
    *object = static_cast<IStream*>(this);
    AddRef();
    return S_OK;
}

ULONG STDMETHODCALLTYPE FileMgrStream::AddRef()
{
    return static_cast<ULONG>(InterlockedIncrement(&refCount));
}

ULONG STDMETHODCALLTYPE FileMgrStream::Release()
{
    ULONG remaining = static_cast<ULONG>(InterlockedDecrement(&refCount));
    if (!remaining)
        delete this;
    return remaining;
}

bool FileMgrStream::Open(const wchar_t* fileName, bool keepResource)
{
    (void)keepResource;
    if (!fileName)
        return false;
    HANDLE file = CreateFileW(fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD fileSize = GetFileSize(file, 0);
    if (fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(file);
        return false;
    }
    unsigned char* data = new unsigned char[fileSize ? fileSize : 1];
    DWORD read = 0;
    BOOL ok = ReadFile(file, data, fileSize, &read, 0);
    CloseHandle(file);
    if (!ok || read != fileSize)
    {
        delete[] data;
        return false;
    }
    if (ownsBuffer)
        delete[] buffer;
    buffer = data;
    size = fileSize;
    position = 0;
    ownsBuffer = true;
    return true;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Read(void* dest, ULONG count, ULONG* readCount)
{
    if (!buffer)
        return E_UNEXPECTED;

    if (position >= size)
        return S_FALSE;
    const ULONG available = size - position;
    const ULONG amount = count < available ? count : available;
    if (amount)
    {
        if (!dest)
            return E_POINTER;
        memcpy(dest, buffer + position, amount);
        position += amount;
    }
    if (readCount)
        *readCount = amount;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Write(const void*, ULONG, ULONG*)
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Seek(LARGE_INTEGER move, DWORD origin, ULARGE_INTEGER* newPosition)
{
    if (!buffer)
        return E_UNEXPECTED;

    DWORD target = move.LowPart;
    switch (origin)
    {
    case STREAM_SEEK_SET:
        break;
    case STREAM_SEEK_CUR:
        target += position;
        break;
    case STREAM_SEEK_END:
        target += size;
        break;
    default:
        return E_INVALIDARG;
    }
    if (target >= size)
        return E_INVALIDARG;
    position = target;
    if (newPosition)
        newPosition->QuadPart = position;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::SetSize(ULARGE_INTEGER)
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*)
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Commit(DWORD)
{
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Revert()
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)
{
    return E_NOTIMPL;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Stat(STATSTG* stat, DWORD flags)
{
    if (!stat || flags != STATFLAG_NONAME)
        return E_INVALIDARG;
    if (!buffer)
        return E_UNEXPECTED;
    ZeroMemory(stat, sizeof(*stat));
    stat->type = STGTY_STREAM;
    stat->cbSize.QuadPart = size;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FileMgrStream::Clone(IStream**)
{
    return E_NOTIMPL;
}

IStream* FileMgrStream::FromMemory(const void* data, unsigned int size)
{
    if (!data || !size)
        return 0;
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!memory)
        return 0;
    void* destination = GlobalLock(memory);
    if (!destination)
    {
        GlobalFree(memory);
        return 0;
    }
    memcpy(destination, data, size);
    GlobalUnlock(memory);

    IStream* stream = 0;
    if (FAILED(CreateStreamOnHGlobal(memory, TRUE, &stream)))
    {
        GlobalFree(memory);
        return 0;
    }
    return stream;
}

static DialogHelper::ResourceLoader g_resourceLoader;

void __stdcall DialogHelper::SetResourceLoader(ResourceLoader loader)
{
    g_resourceLoader = loader;
}

IStream* __stdcall DialogHelper::StreamFromFileCallback(const wchar_t* fileName)
{
    if (!fileName)
        return 0;
    if (g_resourceLoader)
    {
        const unsigned char* data = 0;
        unsigned int size = 0;
        if (g_resourceLoader(fileName, &data, &size) && data && size)
        {
            IStream* stream = FileMgrStream::FromMemory(data, size);
            if (stream)
                return stream;
        }
    }
    FileMgrStream* stream = new FileMgrStream();
    if (!stream->Open(fileName, false))
    {
        stream->Release();
        return 0;
    }
    return stream;
}
