#pragma once
#include "wma.h"
#include <math.h>
#include <dsound.h>
#include <vector>

namespace BoardWindow
{
class Sound
{
    struct Clip
    {
        std::vector<IDirectSoundBuffer*> voices;
        bool tried;
        Clip() : tried(false) {}
        ~Clip()
        {
            Release();
        }

        void Release()
        {
            for (size_t i = 0; i < voices.size(); ++i)
                voices[i]->Release();
            voices.clear();
        }

        void Load(IDirectSound8* device, HMODULE module, const wchar_t* name)
        {
            tried = true;
            wchar_t path[MAX_PATH];
            swprintf_s(path, MAX_PATH, L"AUDIO\\SFX\\%s.WMA", name);
            HRSRC resource = FindResourceW(module, path, L"DATA");
            if (!resource)
                return;
            const unsigned char* bytes =
                static_cast<const unsigned char*>(LockResource(LoadResource(module, resource)));
            WAVEFORMATEX format = {};
            unsigned char* samples = 0;
            unsigned int size = 0;
            if (!DecodeWma(bytes, SizeofResource(module, resource), &format, &samples, &size))
                return;
            DSBUFFERDESC desc = {};
            desc.dwSize = sizeof desc;
            desc.dwFlags = DSBCAPS_CTRLVOLUME;
            desc.dwBufferBytes = size;
            desc.lpwfxFormat = &format;
            IDirectSoundBuffer* buffer = 0;
            if (SUCCEEDED(device->CreateSoundBuffer(&desc, &buffer, 0)))
            {
                void* data = 0;
                DWORD bytesWritten = 0;
                if (SUCCEEDED(buffer->Lock(0, size, &data, &bytesWritten, 0, 0, 0)))
                {
                    memcpy(data, samples, bytesWritten);
                    if (SUCCEEDED(buffer->Unlock(data, bytesWritten, 0, 0)) && bytesWritten == size)
                        voices.push_back(buffer);
                }
                if (voices.empty())
                    buffer->Release();
            }
            delete[] samples;
        }

        IDirectSoundBuffer* FreeVoice(IDirectSound8* device, unsigned int limit)
        {
            for (size_t i = 0; i < voices.size(); ++i)
            {
                DWORD status = 0;
                if (SUCCEEDED(voices[i]->GetStatus(&status)) && !(status & DSBSTATUS_PLAYING))
                    return voices[i];
            }

            if (voices.empty() || voices.size() >= limit)
                return 0;
            IDirectSoundBuffer* copy = 0;
            if (FAILED(device->DuplicateSoundBuffer(voices.front(), &copy)))
                return 0;
            voices.push_back(copy);
            return copy;
        }
    };

    Clip clips[17];
    const wchar_t* library;
    HRESULT com;
    IDirectSound8* device;
    HWND window;

    bool Open()
    {
        if (device)
            return true;
        if (FAILED(DirectSoundCreate8(0, &device, 0)))
            return false;
        if (SUCCEEDED(device->SetCooperativeLevel(window, DSSCL_NORMAL)))
            return true;
        device->Release();
        device = 0;
        return false;
    }

  public:
    bool enabled;

    explicit Sound(const wchar_t* name)
        : library(name), com(CoInitialize(0)), device(0), window(GetDesktopWindow()), enabled(true)
    {
    }
    ~Sound()
    {
        Stop();
        for (size_t i = 0; i < sizeof clips / sizeof clips[0]; ++i)
            clips[i].Release();
        if (device)
            device->Release();
        if (SUCCEEDED(com))
            CoUninitialize();
    }

    void Attach(HWND owner)
    {
        window = owner;
        if (device)
            device->SetCooperativeLevel(owner, DSSCL_NORMAL);
    }

    void Stop(unsigned int index)
    {
        if (index >= sizeof clips / sizeof clips[0])
            return;
        for (size_t i = 0; i < clips[index].voices.size(); ++i)
            clips[index].voices[i]->Stop();
    }

    void Stop()
    {
        for (unsigned int i = 0; i < sizeof clips / sizeof clips[0]; ++i)
            Stop(i);
    }

    bool Play(unsigned int index, const wchar_t* name, unsigned int volume = 100, unsigned int limit = 1)
    {
        if (!enabled || index >= sizeof clips / sizeof clips[0] || !Open())
            return false;
        Clip& clip = clips[index];
        if (!clip.tried)
        {
            Resources data(library);
            if (data.module)
                clip.Load(device, data.module, name);
        }
        IDirectSoundBuffer* voice = clip.FreeVoice(device, limit);
        if (!voice)
            return false;

        LONG attenuation = volume ? static_cast<LONG>(300.0 * log(volume / 100.0) / log(2.0)) : DSBVOLUME_MIN;
        if (FAILED(voice->SetVolume(attenuation)) || FAILED(voice->SetCurrentPosition(0)))
            return false;
        return SUCCEEDED(voice->Play(0, 0, 0));
    }
};
}
