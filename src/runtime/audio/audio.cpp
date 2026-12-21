#include "../../purbleplace/gamewindow.h"
#include "wma.h"
#include "audio.h"
#include "widgets.h"
#include "xmlnode.h"
#include <windows.h>
#include <mmsystem.h>
#include <objbase.h>
#include <dsound.h>
#include <math.h>
#include <string.h>
#include <wchar.h>

#pragma intrinsic(wcslen)

extern HWND g_hWnd;

// GLOBAL: PURBLEPLACE 0x010bb670
Audio* g_pAudio;

namespace
{

unsigned short ReadLE16(const unsigned char* data)
{
    return static_cast<unsigned short>(data[0] | (data[1] << 8));
}

unsigned int ReadLE32(const unsigned char* data)
{
    return static_cast<unsigned int>(data[0]) | (static_cast<unsigned int>(data[1]) << 8) |
           (static_cast<unsigned int>(data[2]) << 16) | (static_cast<unsigned int>(data[3]) << 24);
}

bool ParseWav(const unsigned char* data, unsigned int size, WAVEFORMATEX* format, unsigned char** pcm,
              unsigned int* pcmSize)
{
    if (!data || size < 12 || memcmp(data, "RIFF", 4) != 0 || memcmp(data + 8, "WAVE", 4) != 0)
        return false;
    WAVEFORMATEX wfx = {};
    bool haveFormat = false;
    const unsigned char* dataChunk = 0;
    unsigned int dataSize = 0;
    unsigned int offset = 12;
    while (offset + 8 <= size)
    {
        const unsigned char* id = data + offset;
        unsigned int chunkSize = ReadLE32(data + offset + 4);
        offset += 8;
        if (chunkSize > size - offset)
            return false;
        if (!memcmp(id, "fmt ", 4))
        {
            if (chunkSize < 16)
                return false;
            memcpy(&wfx, data + offset, 16);
            wfx.cbSize = 0;
            if (chunkSize >= 18)
                wfx.cbSize = ReadLE16(data + offset + 16);
            haveFormat = true;
        }
        else if (!memcmp(id, "data", 4))
        {
            dataChunk = data + offset;
            dataSize = chunkSize;
        }
        offset += chunkSize + (chunkSize & 1);
    }
    if (!haveFormat || !dataChunk || !dataSize)
        return false;
    if (wfx.wFormatTag != WAVE_FORMAT_PCM || !wfx.nChannels || !wfx.nSamplesPerSec || !wfx.wBitsPerSample ||
        !wfx.nBlockAlign)
        return false;
    if (wfx.nBlockAlign > 1)
        dataSize -= dataSize % wfx.nBlockAlign;
    if (!dataSize)
        return false;
    unsigned char* copy = new unsigned char[dataSize];
    if (!copy)
        return false;
    memcpy(copy, dataChunk, dataSize);
    wfx.cbSize = 0;
    *format = wfx;
    *pcm = copy;
    *pcmSize = dataSize;
    return true;
}

long ComputeBufferVolume(const Audio* audio, unsigned int volume)
{
    if (!audio)
        return DSBVOLUME_MIN;
    float ratio = (audio->masterVolume / 100.0f) * (audio->effectVolume / 100.0f) * (volume / 100.0f);
    if (ratio <= 0.001f)
        return DSBVOLUME_MIN;
    double level = log(static_cast<double>(ratio)) * 300.0 / log(2.0);
    if (level < static_cast<double>(DSBVOLUME_MIN))
        return DSBVOLUME_MIN;
    if (level > 0.0)
        return 0;
    return static_cast<long>(level);
}

long ComputeMusicVolume(const Audio* audio)
{
    if (!audio)
        return DSBVOLUME_MIN;
    float ratio = (audio->masterVolume / 100.0f) * (audio->musicVolume / 100.0f);
    if (ratio <= 0.001f)
        return DSBVOLUME_MIN;
    double level = log(static_cast<double>(ratio)) * 300.0 / log(2.0);
    if (level < static_cast<double>(DSBVOLUME_MIN))
        return DSBVOLUME_MIN;
    if (level > 0.0)
        return 0;
    return static_cast<long>(level);
}

struct AudioClip
{
    wchar_t* resourcePath;
    unsigned int bufferCount;
    unsigned int* volumes;
    bool decodeAttempted;
    bool decodeSucceeded;
    bool bufferAttempted;
    WAVEFORMATEX format;
    unsigned char* pcm;
    unsigned int pcmSize;
    IDirectSoundBuffer** buffers;

    AudioClip();
    ~AudioClip();
    bool Init(const wchar_t* path, unsigned int buffers);
    bool EnsureDecoded();
    bool EnsureBuffers(Audio* audio);
    void ReleaseBuffers();
    void StopBuffers();
    void StopBuffer(unsigned int index);
    bool Play(Audio* audio, bool loop, unsigned int* handle);
    void SetVolume(unsigned int volume, unsigned int index);
    unsigned int GetVolume(unsigned int index) const;
};

AudioClip::AudioClip()
{
    resourcePath = 0;
    bufferCount = 0;
    volumes = 0;
    decodeAttempted = false;
    decodeSucceeded = false;
    bufferAttempted = false;
    memset(&format, 0, sizeof(format));
    pcm = 0;
    pcmSize = 0;
    buffers = 0;
}

AudioClip::~AudioClip()
{
    StopBuffers();
    ReleaseBuffers();
    delete[] buffers;
    delete[] volumes;
    delete[] pcm;
    delete[] resourcePath;
}

bool AudioClip::Init(const wchar_t* path, unsigned int buffersCount)
{
    if (!path || !*path || !buffersCount)
        return false;
    size_t length = wcslen(path);
    resourcePath = new wchar_t[length + 1];
    if (!resourcePath)
        return false;
    wcscpy_s(resourcePath, length + 1, path);
    bufferCount = buffersCount;
    volumes = new unsigned int[bufferCount];
    if (!volumes)
        return false;
    for (unsigned int i = 0; i < bufferCount; ++i)
        volumes[i] = 100;
    return true;
}

static const wchar_t* MahjongSoundFallback(const wchar_t* path)
{
    if (!_wcsicmp(path, L"Audio\\SFX\\Mahjong_PieceClack01.wma") ||
        !_wcsicmp(path, L"Audio\\SFX\\Mahjong_PieceClack02.wma"))
        return L"Audio\\SFX\\Mahjong_PieceClack03.wma";
    if (!_wcsicmp(path, L"Audio\\SFX\\Mahjong_NoMatches.wma"))
        return L"Audio\\SFX\\Mahjong_IllegalMove.wma";
    return 0;
}

bool AudioClip::EnsureDecoded()
{
    if (decodeAttempted)
        return decodeSucceeded;
    decodeAttempted = true;
    if (!resourcePath || !g_pXmlManager)
        return false;
    const unsigned char* data = 0;
    unsigned int size = 0;
    if (!g_pXmlManager->LoadResourceBytes(resourcePath, &data, &size) || !data || !size)
        return false;
    if (size >= 3 && data[0] == 0xff && data[1] == 0xd8 && data[2] == 0xff)
    {
        const wchar_t* fallback = MahjongSoundFallback(resourcePath);
        if (!fallback || !g_pXmlManager->LoadResourceBytes(fallback, &data, &size) || !data || !size)
            return false;
    }
    const wchar_t* extension = wcsrchr(resourcePath, L'.');
    bool decoded = false;
    if (extension && _wcsicmp(extension, L".wma") == 0)
        decoded = DecodeWma(data, size, &format, &pcm, &pcmSize);
    else if (extension && _wcsicmp(extension, L".wav") == 0)
        decoded = ParseWav(data, size, &format, &pcm, &pcmSize);
    ResetFrameClock();
    decodeSucceeded = decoded;
    return decodeSucceeded;
}

void AudioClip::ReleaseBuffers()
{
    if (buffers)
    {
        for (unsigned int i = 0; i < bufferCount; ++i)
        {
            if (buffers[i])
            {
                buffers[i]->Release();
                buffers[i] = 0;
            }
        }
    }
}

void AudioClip::StopBuffers()
{
    if (!buffers)
        return;
    for (unsigned int i = 0; i < bufferCount; ++i)
        StopBuffer(i);
}

void AudioClip::StopBuffer(unsigned int index)
{
    if (!buffers || index >= bufferCount || !buffers[index])
        return;
    buffers[index]->Stop();
    buffers[index]->SetCurrentPosition(0);
}

bool AudioClip::EnsureBuffers(Audio* audio)
{
    if (buffers)
        return true;
    if (bufferAttempted)
        return false;
    bufferAttempted = true;
    if (!audio || !audio->ds || !EnsureDecoded())
        return false;
    buffers = new IDirectSoundBuffer*[bufferCount];
    if (!buffers)
        return false;
    for (unsigned int i = 0; i < bufferCount; ++i)
        buffers[i] = 0;
    DSBUFFERDESC description = {};
    description.dwSize = sizeof(DSBUFFERDESC);
    description.dwFlags = DSBCAPS_CTRLVOLUME;
    description.dwBufferBytes = pcmSize;
    description.lpwfxFormat = &format;
    for (unsigned int i = 0; i < bufferCount; ++i)
    {
        IDirectSoundBuffer* buffer = 0;
        HRESULT hr = audio->ds->CreateSoundBuffer(&description, &buffer, 0);
        if (FAILED(hr) || !buffer)
        {
            ReleaseBuffers();
            return false;
        }
        LPVOID ptr1 = 0;
        LPVOID ptr2 = 0;
        DWORD bytes1 = 0;
        DWORD bytes2 = 0;
        hr = buffer->Lock(0, pcmSize, &ptr1, &bytes1, &ptr2, &bytes2, 0);
        if (FAILED(hr))
        {
            buffer->Release();
            ReleaseBuffers();
            return false;
        }
        if (ptr1 && bytes1)
            memcpy(ptr1, pcm, bytes1);
        if (ptr2 && bytes2)
            memcpy(ptr2, pcm + bytes1, bytes2);
        buffer->Unlock(ptr1, bytes1, ptr2, bytes2);
        buffers[i] = buffer;
    }
    return true;
}

bool AudioClip::Play(Audio* audio, bool loop, unsigned int* handle)
{
    if (!EnsureBuffers(audio))
        return false;
    IDirectSoundBuffer* chosen = 0;
    unsigned int chosenIndex = 0;
    for (unsigned int index = 0; index < bufferCount; ++index)
    {
        IDirectSoundBuffer* buffer = buffers[index];
        if (!buffer)
            continue;
        DWORD status = 0;
        if (FAILED(buffer->GetStatus(&status)) || !(status & DSBSTATUS_PLAYING))
        {
            chosen = buffer;
            chosenIndex = index;
            break;
        }
    }
    if (!chosen)
        return false;
    chosen->Stop();
    chosen->SetCurrentPosition(0);
    chosen->SetVolume(ComputeBufferVolume(audio, GetVolume(0)));
    HRESULT hr = chosen->Play(0, 0, loop ? DSBPLAY_LOOPING : 0);
    if (FAILED(hr))
        return false;
    if (handle)
        *handle = chosenIndex;
    return true;
}

void AudioClip::SetVolume(unsigned int volume, unsigned int index)
{
    if (!volumes || index >= bufferCount)
        return;
    if (volume > 100)
        volume = 100;
    volumes[index] = volume;
    if (buffers && buffers[index] && g_pAudio)
        buffers[index]->SetVolume(ComputeBufferVolume(g_pAudio, volume));
}

unsigned int AudioClip::GetVolume(unsigned int index) const
{
    if (!volumes || index >= bufferCount)
        return 100;
    return volumes[index];
}

AudioClip** g_soundEffects;
unsigned int g_soundEffectCount;
AudioClip** g_musicStreams;
unsigned int g_musicStreamCount;

void ClearClipList(AudioClip**& list, unsigned int& count)
{
    if (list)
    {
        for (unsigned int i = 0; i < count; ++i)
            delete list[i];
        delete[] list;
        list = 0;
    }
    count = 0;
}

AudioClip** LoadClipSection(const XmlNode* section, const wchar_t* resourcePrefix, bool music, unsigned int& count)
{
    count = 0;
    if (!section)
        return 0;
    unsigned int childCount = section->GetChildCount();
    if (!childCount)
        return 0;
    AudioClip** clips = new AudioClip*[childCount];
    if (!clips)
        return 0;
    for (unsigned int i = 0; i < childCount; ++i)
        clips[i] = 0;
    for (unsigned int i = 0; i < childCount; ++i)
    {
        const XmlNode* child = section->GetChild(i);
        if (!child)
            continue;
        wchar_t file[256] = {};
        if (!child->GetXmlString(file, 256, L"/File") || !file[0])
            continue;
        wchar_t path[512];
        wcscpy_s(path, 512, resourcePrefix);
        wcscat_s(path, 512, file);
        const wchar_t* extension = wcsrchr(path, L'.');
        if (!extension || (_wcsicmp(extension, L".wma") != 0 && _wcsicmp(extension, L".wav") != 0))
            continue;
        const unsigned char* data = 0;
        unsigned int dataSize = 0;
        if (!g_pXmlManager || !g_pXmlManager->LoadResourceBytes(path, &data, &dataSize) || !data || !dataSize)
            continue;
        unsigned int buffers = music ? 1u : child->GetXmlUInt(L"/Buffers", 1u);
        if (!buffers)
            buffers = 1;
        if (buffers > 64)
            buffers = 64;
        AudioClip* clip = new AudioClip;
        if (!clip)
            continue;
        if (!clip->Init(path, buffers))
        {
            delete clip;
            continue;
        }
        unsigned int volume = child->GetXmlUInt(L"/Volume", 100u);
        if (volume > 100)
            volume = 100;
        clip->SetVolume(volume, 0);
        clips[i] = clip;
    }
    count = childCount;
    return clips;
}

}

Audio::Audio()
{
    masterVolume = 100;
    musicVolume = 100;
    effectVolume = 100;
    ds = 0;
    cooperativeLevel = 2;
}

Audio::~Audio()
{
    Cleanup();
}

bool Audio::Initialize()
{
    if (ds)
    {
        Cleanup();
    }
    HRESULT hr = DirectSoundCreate8(0, &ds, 0);
    if (FAILED(hr) || !ds)
    {
        ds = 0;
        return true;
    }
    hr = ds->SetCooperativeLevel(g_hWnd, cooperativeLevel);
    if (FAILED(hr))
    {
        ds->Release();
        ds = 0;
    }
    return true;
}

void Audio::Cleanup()
{
    if (ds)
    {
        ds->Release();
        ds = 0;
    }
}

void Audio::SetMasterVolume(int volume)
{
    if (volume < 0)
        volume = 0;
    else if (volume > 100)
        volume = 100;
    masterVolume = volume;
    SetMusicVolume(musicVolume);
}

void Audio::SetMusicVolume(int volume)
{
    if (volume < 0)
        volume = 0;
    else if (volume > 100)
        volume = 100;
    musicVolume = volume;
    long level = ComputeMusicVolume(this);
    for (unsigned int i = 0; i < g_musicStreamCount; ++i)
    {
        AudioClip* clip = g_musicStreams ? g_musicStreams[i] : 0;
        if (!clip || !clip->buffers)
            continue;
        for (unsigned int b = 0; b < clip->bufferCount; ++b)
        {
            if (clip->buffers[b])
                clip->buffers[b]->SetVolume(level);
        }
    }
}

bool __stdcall GameAudio::PlaySoundProto(int soundId, bool loop, unsigned int* handle)
{
    if (soundId < 0 || static_cast<unsigned int>(soundId) >= g_soundEffectCount || !g_pAudio)
        return false;
    AudioClip* clip = g_soundEffects ? g_soundEffects[soundId] : 0;
    if (!clip)
        return false;
    return clip->Play(g_pAudio, loop, handle);
}

void __stdcall GameAudio::StopSound(int soundId, unsigned int bufferIndex)
{
    if (soundId < 0 || static_cast<unsigned int>(soundId) >= g_soundEffectCount)
        return;
    AudioClip* clip = g_soundEffects ? g_soundEffects[soundId] : 0;
    if (clip)
        clip->StopBuffer(bufferIndex);
}

void __stdcall GameAudio::StopAllSounds()
{

    for (unsigned int i = 0; i < g_soundEffectCount; ++i)
        GameAudio::StopSound(static_cast<int>(i), 0);
}

void __stdcall GameAudio::SetSoundVolume(int soundId, int volume, unsigned int bufferIndex)
{
    if (soundId < 0 || static_cast<unsigned int>(soundId) >= g_soundEffectCount)
        return;
    AudioClip* clip = g_soundEffects ? g_soundEffects[soundId] : 0;
    if (!clip)
        return;
    if (volume < 0)
        volume = 0;
    else if (volume > 100)
        volume = 100;
    clip->SetVolume(static_cast<unsigned int>(volume), bufferIndex);
}

void __stdcall GameAudio::SetMusicVolume(int soundId, int volume)
{
    if (soundId < 0 || static_cast<unsigned int>(soundId) >= g_musicStreamCount)
        return;
    AudioClip* clip = g_musicStreams ? g_musicStreams[soundId] : 0;
    if (!clip)
        return;
    if (volume < 0)
        volume = 0;
    else if (volume > 100)
        volume = 100;
    clip->SetVolume(static_cast<unsigned int>(volume), 0);
}

void __stdcall GameAudio::CleanupGameAudio()
{
    ClearClipList(g_soundEffects, g_soundEffectCount);
    ClearClipList(g_musicStreams, g_musicStreamCount);
}

void __stdcall GameAudio::LoadGameAudio(const XmlNode* root, bool reload)
{
    if (reload)
        CleanupGameAudio();
    else if (g_soundEffects || g_musicStreams)
        CleanupGameAudio();
    if (!root)
        return;
    const XmlNode* music = root->XPathElementSearchSingle(L"/Music");
    const XmlNode* sounds = root->XPathElementSearchSingle(L"/Sounds");
    g_musicStreams = LoadClipSection(music, L"Audio\\Music\\", true, g_musicStreamCount);
    g_soundEffects = LoadClipSection(sounds, L"Audio\\SFX\\", false, g_soundEffectCount);
    for (unsigned int i = 0; i < g_musicStreamCount; ++i)
    {
        if (g_musicStreams && g_musicStreams[i])
            GameAudio::SetMusicVolume(static_cast<int>(i), static_cast<int>(g_musicStreams[i]->GetVolume(0)));
    }
    for (unsigned int i = 0; i < g_soundEffectCount; ++i)
    {
        if (g_soundEffects && g_soundEffects[i])
            GameAudio::SetSoundVolume(static_cast<int>(i), static_cast<int>(g_soundEffects[i]->GetVolume(0)), 0);
    }
}

void __stdcall GameAudio::LoadGameAudio(bool load)
{
    if (!g_pXmlManager)
        return;
    const XmlNode* root = g_pXmlManager->GetXml(L"Audio/Audio.xml");
    if (!root)
        return;
    GameAudio::LoadGameAudio(root, load);
}

bool __stdcall GameAudio::ForceLoadResource(unsigned int id, bool resetTimer)
{
    (void)resetTimer;
    if (id >= g_soundEffectCount)
        return false;
    AudioClip* clip = g_soundEffects ? g_soundEffects[id] : 0;
    if (!clip)
        return false;
    return clip->EnsureDecoded();
}

bool __stdcall GameAudio::Pin(unsigned int id)
{
    if (id >= g_soundEffectCount)
        return false;
    AudioClip* clip = g_soundEffects ? g_soundEffects[id] : 0;
    if (!clip)
        return false;
    clip->EnsureDecoded();
    return true;
}

void __stdcall GameAudio::Unpin(unsigned int id)
{
    (void)id;
}
