#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <objbase.h>

#if defined(_MSC_VER) && _MSC_VER <= 1400
typedef unsigned __int64 QWORD;

typedef struct _WMMediaType
{
    GUID majortype;
    GUID subtype;
    BOOL bFixedSizeSamples;
    BOOL bTemporalCompression;
    ULONG lSampleSize;
    GUID formattype;
    IUnknown* pUnk;
    ULONG cbFormat;
    BYTE* pbFormat;
} WM_MEDIA_TYPE;

struct INSSBuffer : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetLength(DWORD* length) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetLength(DWORD length) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxLength(DWORD* length) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(BYTE** buffer) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBufferAndLength(BYTE** buffer, DWORD* length) = 0;
};

struct IWMMediaProps : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE GetType(GUID* type) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMediaType(WM_MEDIA_TYPE* type, DWORD* size) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMediaType(WM_MEDIA_TYPE* type) = 0;
};

struct IWMOutputMediaProps : public IWMMediaProps
{
    virtual HRESULT STDMETHODCALLTYPE GetStreamGroupName(WCHAR* name, WORD* length) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetConnectionName(WCHAR* name, WORD* length) = 0;
};

struct IWMSyncReader : public IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE Open(const WCHAR* filename) = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRange(QWORD start, LONGLONG duration) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRangeByFrame(WORD stream, QWORD frame, LONGLONG count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNextSample(WORD stream, INSSBuffer** sample, QWORD* time, QWORD* duration,
                                                    DWORD* flags, DWORD* output, WORD* streamNumber) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetStreamsSelected(WORD count, WORD* streams, void* selections) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamSelected(WORD stream, void* selection) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetReadStreamSamples(WORD stream, BOOL compressed) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetReadStreamSamples(WORD stream, BOOL* compressed) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputSetting(DWORD output, const WCHAR* name, void* type, BYTE* value,
                                                       WORD* length) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOutputSetting(DWORD output, const WCHAR* name, int type, const BYTE* value,
                                                       WORD length) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputCount(DWORD* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputProps(DWORD output, IWMOutputMediaProps** props) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetOutputProps(DWORD output, IWMOutputMediaProps* props) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputFormatCount(DWORD output, DWORD* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputFormat(DWORD output, DWORD format, IWMOutputMediaProps** props) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputNumberForStream(WORD stream, DWORD* output) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamNumberForOutput(DWORD output, WORD* stream) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxOutputSampleSize(DWORD output, DWORD* size) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxStreamSampleSize(WORD stream, DWORD* size) = 0;
    virtual HRESULT STDMETHODCALLTYPE OpenStream(IStream* stream) = 0;
};
#else
#include <wmsdk.h>
#endif

namespace
{
typedef HRESULT(STDMETHODCALLTYPE* WMCreateSyncReaderProc)(IUnknown*, DWORD, IWMSyncReader**);

HMODULE g_wmvcoreModule;
WMCreateSyncReaderProc g_createSyncReader;

bool EnsureWmvcore()
{
    if (!g_wmvcoreModule)
    {
        g_wmvcoreModule = LoadLibraryW(L"wmvcore.dll");
        if (g_wmvcoreModule)
            g_createSyncReader =
                reinterpret_cast<WMCreateSyncReaderProc>(GetProcAddress(g_wmvcoreModule, "WMCreateSyncReader"));
    }
    return g_createSyncReader != 0;
}

bool AppendBytes(unsigned char*& buffer, unsigned int& size, unsigned int& capacity, const unsigned char* data,
                 unsigned int length)
{
    if (!length)
        return true;
    if (length > 0x7fffffffu - size)
        return false;
    unsigned int needed = size + length;
    if (needed > capacity)
    {
        unsigned int newCapacity = capacity ? capacity : 65536;
        while (newCapacity < needed)
        {
            if (newCapacity > 0x3fffffffu)
            {
                newCapacity = needed;
                break;
            }
            newCapacity *= 2;
        }
        unsigned char* resized = new unsigned char[newCapacity];
        if (!resized)
            return false;
        if (size)
            memcpy(resized, buffer, size);
        delete[] buffer;
        buffer = resized;
        capacity = newCapacity;
    }
    memcpy(buffer + size, data, length);
    size = needed;
    return true;
}

bool DecodeWma(const unsigned char* data, unsigned int size, WAVEFORMATEX* format, unsigned char** pcm,
               unsigned int* pcmSize)
{
    if (!data || !size || !EnsureWmvcore())
        return false;
    HGLOBAL global = GlobalAlloc(GMEM_MOVEABLE, size);
    if (!global)
        return false;
    void* locked = GlobalLock(global);
    if (!locked)
    {
        GlobalFree(global);
        return false;
    }
    memcpy(locked, data, size);
    GlobalUnlock(global);

    IStream* stream = 0;
    if (FAILED(CreateStreamOnHGlobal(global, TRUE, &stream)))
    {
        GlobalFree(global);
        return false;
    }

    IWMSyncReader* reader = 0;
    if (FAILED(g_createSyncReader(0, 1, &reader)) || !reader)
    {
        stream->Release();
        return false;
    }
    HRESULT hr = reader->OpenStream(stream);
    if (FAILED(hr))
    {
        reader->Release();
        stream->Release();
        return false;
    }

    DWORD outputCount = 0;
    if (FAILED(reader->GetOutputCount(&outputCount)) || outputCount == 0)
    {
        reader->Close();
        reader->Release();
        stream->Release();
        return false;
    }

    IWMOutputMediaProps* props = 0;
    hr = reader->GetOutputFormat(0, 0, &props);
    if (FAILED(hr) || !props)
    {
        reader->Close();
        reader->Release();
        stream->Release();
        return false;
    }
    DWORD mediaSize = 0;
    props->GetMediaType(0, &mediaSize);
    if (!mediaSize)
    {
        props->Release();
        reader->Close();
        reader->Release();
        stream->Release();
        return false;
    }
    unsigned char* mediaBuffer = new unsigned char[mediaSize];
    if (!mediaBuffer)
    {
        props->Release();
        reader->Close();
        reader->Release();
        stream->Release();
        return false;
    }
    hr = props->GetMediaType(reinterpret_cast<WM_MEDIA_TYPE*>(mediaBuffer), &mediaSize);
    WM_MEDIA_TYPE* media = reinterpret_cast<WM_MEDIA_TYPE*>(mediaBuffer);
    bool validFormat = SUCCEEDED(hr) && media->cbFormat >= sizeof(WAVEFORMATEX) && media->pbFormat;
    WAVEFORMATEX wfx = {};
    if (validFormat)
    {
        memcpy(&wfx, media->pbFormat, sizeof(WAVEFORMATEX));
        wfx.cbSize = 0;
        validFormat = wfx.wFormatTag == WAVE_FORMAT_PCM && wfx.nChannels > 0 && wfx.nChannels <= 8 &&
                      wfx.nSamplesPerSec > 0 && wfx.wBitsPerSample > 0 && wfx.nBlockAlign > 0 &&
                      wfx.nAvgBytesPerSec > 0;
    }
    delete[] mediaBuffer;
    props->Release();
    if (!validFormat)
    {
        reader->Close();
        reader->Release();
        stream->Release();
        return false;
    }

    reader->SetRange(0, 0);
    unsigned char* buffer = 0;
    unsigned int bufferSize = 0;
    unsigned int bufferCapacity = 0;
    bool ok = true;
    for (unsigned int iterations = 0; iterations < 100000; ++iterations)
    {
        INSSBuffer* sample = 0;
        QWORD time = 0;
        QWORD duration = 0;
        DWORD flags = 0;
        DWORD output = 0;
        WORD streamNumber = 0;
        hr = reader->GetNextSample(0, &sample, &time, &duration, &flags, &output, &streamNumber);
        if (FAILED(hr) || !sample)
        {
            if (sample)
                sample->Release();
            break;
        }
        BYTE* sampleData = 0;
        DWORD sampleLength = 0;
        HRESULT bufferResult = sample->GetBufferAndLength(&sampleData, &sampleLength);
        if (!SUCCEEDED(bufferResult) || !sampleData || !sampleLength)
        {
            sample->Release();
            break;
        }
        if (!AppendBytes(buffer, bufferSize, bufferCapacity, sampleData, sampleLength))
        {
            ok = false;
            sample->Release();
            break;
        }
        sample->Release();
    }
    reader->Close();
    reader->Release();
    stream->Release();
    if (!ok || !buffer || !bufferSize)
    {
        delete[] buffer;
        return false;
    }
    unsigned int alignment = wfx.nBlockAlign;
    if (alignment > 1 && bufferSize >= alignment)
        bufferSize -= bufferSize % alignment;
    if (!bufferSize)
    {
        delete[] buffer;
        return false;
    }
    *format = wfx;
    *pcm = buffer;
    *pcmSize = bufferSize;
    return true;
}

}
