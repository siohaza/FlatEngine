#include "csound.h"
#include <new>

// FUNCTION: CHESS 0x010487a0
CSoundManager::CSoundManager()
{
    m_pDSound = 0;
}

// FUNCTION: CHESS 0x010487a6
CSoundManager::~CSoundManager()
{
    if (m_pDSound)
    {
        m_pDSound->Release();
        m_pDSound = 0;
    }
}

// FUNCTION: CHESS 0x010487bc
long CSoundManager::Initialize(HWND hWnd, DWORD dwCoopLevel)
{
    if (m_pDSound)
    {
        m_pDSound->Release();
        m_pDSound = 0;
    }
    HRESULT hr = DirectSoundCreate8(0, &m_pDSound, 0);
    if (hr >= 0)
    {
        hr = m_pDSound->SetCooperativeLevel(hWnd, dwCoopLevel);
        if (hr >= 0)
            return 0;
    }
    return hr;
}

// FUNCTION: CHESS 0x010487fa
long CSound::RestoreBuffer(IDirectSoundBuffer* pDSBuffer, int* pbWasRestored)
{
    if (!pDSBuffer)
        return CO_E_NOTINITIALIZED;
    if (pbWasRestored)
        *pbWasRestored = 0;
    DWORD status;
    long hr = pDSBuffer->GetStatus(&status);
    if (hr >= 0)
    {
        if (status & DSBSTATUS_BUFFERLOST)
        {
            do
            {
                hr = pDSBuffer->Restore();
                if (hr == DSERR_BUFFERLOST)
                    Sleep(10);
            } while ((hr = pDSBuffer->Restore()) == DSERR_BUFFERLOST);
            if (pbWasRestored)
                *pbWasRestored = 1;
            return 0;
        }
        return 1;
    }
    return hr;
}

// FUNCTION: CHESS 0x01048867
IDirectSoundBuffer* CSound::GetFreeBuffer()
{
    if (!m_apDSBuffer)
        return 0;
    unsigned int i = 0;
    bool allUsed = m_dwNumBuffers == 0;
    if (m_dwNumBuffers)
    {
        for (; i < m_dwNumBuffers; ++i)
        {
            IDirectSoundBuffer* buffer = m_apDSBuffer[i];
            if (buffer)
            {
                DWORD status;
                buffer->GetStatus(&status);
                if ((status & 1) == 0)
                    break;
            }
        }
        allUsed = i == m_dwNumBuffers;
    }
    if (allUsed)
        return m_apDSBuffer[rand() % m_dwNumBuffers];
    return m_apDSBuffer[i];
}

// FUNCTION: CHESS 0x010488ca
CWaveFile::CWaveFile()
{
    m_pwfx = 0;
    m_hmmio = 0;
    m_pResourceBuffer = 0;
    m_dwSize = 0;
    m_bIsReadingFromMemory = FALSE;
}

// FUNCTION: CHESS 0x010488e3
long CWaveFile::ReadMMIO()
{
    MMCKINFO ckIn;
    DWORD formatHeader[4];
    m_pwfx = 0;
    if (mmioDescend(m_hmmio, &m_ckRiff, 0, 0))
        return E_FAIL;
    if (m_ckRiff.ckid != 0x46464952 || m_ckRiff.fccType != 0x45564157)
        return E_FAIL;
    ckIn.ckid = 0x20746d66;
    if (mmioDescend(m_hmmio, &ckIn, &m_ckRiff, MMIO_FINDCHUNK) || ckIn.cksize < 16 ||
        mmioRead(m_hmmio, reinterpret_cast<HPSTR>(formatHeader), 16) != 16)
    {
        return E_FAIL;
    }
    if (static_cast<unsigned short>(formatHeader[0]) == 1)
    {
        WAVEFORMATEX* pwfx = static_cast<WAVEFORMATEX*>(operator new[](sizeof(WAVEFORMATEX)));
        m_pwfx = pwfx;
        if (!pwfx)
            return E_FAIL;
        memcpy(pwfx, formatHeader, 16);
        pwfx->cbSize = 0;
    }
    else
    {
        unsigned short cbSize = 0;
        if (mmioRead(m_hmmio, reinterpret_cast<HPSTR>(&cbSize), 2) != 2)
            return E_FAIL;
        WAVEFORMATEX* pwfx = static_cast<WAVEFORMATEX*>(operator new[](sizeof(WAVEFORMATEX) + cbSize));
        m_pwfx = pwfx;
        if (!pwfx)
            return E_FAIL;
        memcpy(pwfx, formatHeader, 16);
        pwfx->cbSize = cbSize;
        if (mmioRead(m_hmmio, reinterpret_cast<HPSTR>(pwfx + 1), cbSize) != cbSize)
        {
            operator delete(m_pwfx);
            m_pwfx = 0;
            return E_FAIL;
        }
    }
    long result = mmioAscend(m_hmmio, &ckIn, 0);
    if (result)
    {
        operator delete(m_pwfx);
        m_pwfx = 0;
        return E_FAIL;
    }
    return result;
}

// FUNCTION: CHESS 0x01048a0f
long CWaveFile::ResetFile()
{
    if (m_bIsReadingFromMemory)
    {
        m_pbDataCur = m_pbData;
        return 0;
    }
    if (!m_hmmio)
        return CO_E_NOTINITIALIZED;
    if (m_dwFlags != 1)
    {
        m_ck.ckid = 0x61746164;
        m_ck.cksize = 0;
        if (mmioCreateChunk(m_hmmio, &m_ck, 0))
            return E_FAIL;
        if (mmioGetInfo(m_hmmio, &m_mmioinfoOut, 0))
            return E_FAIL;
        return 0;
    }
    if (mmioSeek(m_hmmio, m_ckRiff.dwDataOffset + 4, SEEK_SET) == -1)
        return E_FAIL;
    m_ck.ckid = 0x61746164;
    if (mmioDescend(m_hmmio, &m_ck, &m_ckRiff, MMIO_FINDCHUNK))
        return E_FAIL;
    return 0;
}

// FUNCTION: CHESS 0x01048aa6
long CWaveFile::Read(unsigned char* pbData, unsigned long cbData, unsigned long* pcbRead)
{
    if (m_bIsReadingFromMemory)
    {
        if (!m_pbDataCur)
            return CO_E_NOTINITIALIZED;
        if (pcbRead)
            *pcbRead = 0;
        ULONG dataSize = m_ulDataSize;
        unsigned char* dataStart = m_pbData;
        unsigned char* dataCur = m_pbDataCur;
        ULONG toRead = cbData;
        if (dataCur + cbData > dataStart + dataSize)
            toRead = static_cast<ULONG>(dataSize + (dataStart - dataCur));
        memcpy(pbData, dataCur, toRead);
        if (pcbRead)
            *pcbRead = toRead;
        return 0;
    }
    if (!m_hmmio)
        return CO_E_NOTINITIALIZED;
    if (!pbData || !pcbRead)
        return E_INVALIDARG;
    *pcbRead = 0;
    MMIOINFO mmioinfoIn;
    if (mmioGetInfo(m_hmmio, &mmioinfoIn, 0) == 0)
    {
        ULONG bytesToRead = cbData;
        DWORD remaining = m_ck.cksize;
        if (cbData > remaining)
            bytesToRead = remaining;
        m_ck.cksize = remaining - bytesToRead;
        if (bytesToRead == 0)
        {
            if (mmioSetInfo(m_hmmio, &mmioinfoIn, 0) == 0)
            {
                *pcbRead = bytesToRead;
                return 0;
            }
            return E_FAIL;
        }
        ULONG copied = 0;
        while (copied < bytesToRead)
        {
            if (mmioinfoIn.pchNext == mmioinfoIn.pchEndRead)
            {
                if (mmioAdvance(m_hmmio, &mmioinfoIn, 0))
                    return E_FAIL;
                if (mmioinfoIn.pchNext == mmioinfoIn.pchEndRead)
                    return E_FAIL;
            }
            pbData[copied++] = *mmioinfoIn.pchNext++;
        }
        if (mmioSetInfo(m_hmmio, &mmioinfoIn, 0) == 0)
        {
            *pcbRead = bytesToRead;
            return 0;
        }
    }
    return E_FAIL;
}

// FUNCTION: CHESS 0x01048bc0
long CWaveFile::Close()
{
    if (m_dwFlags == 1)
    {
        if (m_hmmio)
        {
            mmioClose(m_hmmio, 0);
            m_hmmio = 0;
        }
        operator delete(m_pResourceBuffer);
        m_pResourceBuffer = 0;
    }
    else
    {
        m_mmioinfoOut.dwFlags |= 0x10000000u;
        if (!m_hmmio)
            return CO_E_NOTINITIALIZED;
        if (mmioSetInfo(m_hmmio, &m_mmioinfoOut, 0))
            return E_FAIL;
        if (mmioAscend(m_hmmio, &m_ck, 0))
            return E_FAIL;
        if (mmioAscend(m_hmmio, &m_ckRiff, 0))
            return E_FAIL;
        mmioSeek(m_hmmio, 0, SEEK_SET);
        if (mmioDescend(m_hmmio, &m_ckRiff, 0, 0))
            return E_FAIL;
        m_ck.ckid = 1952670054u;
        if (!mmioDescend(m_hmmio, &m_ck, &m_ckRiff, MMIO_FINDCHUNK))
        {
            DWORD pch = 0;
            mmioWrite(m_hmmio, reinterpret_cast<HPSTR>(&pch), 4);
            mmioAscend(m_hmmio, &m_ck, 0);
        }
        if (mmioAscend(m_hmmio, &m_ckRiff, 0))
            return E_FAIL;
        mmioClose(m_hmmio, 0);
        m_hmmio = 0;
    }
    return 0;
}

// FUNCTION: CHESS 0x01048cca
long CSound::FillBufferWithSound(IDirectSoundBuffer* pDSB, int bRepeatWav)
{
    if (!pDSB)
        return CO_E_NOTINITIALIZED;
    long hr = RestoreBuffer(pDSB, 0);
    if (hr >= 0)
    {
        unsigned char* buffer = 0;
        DWORD bufferSize = 0;
        hr = pDSB->Lock(0, m_dwDSBufferSize, reinterpret_cast<void**>(&buffer), &bufferSize, 0, 0, 0);
        if (hr >= 0)
        {
            m_pWaveFile->ResetFile();
            DWORD bytesRead = 0;
            hr = m_pWaveFile->Read(buffer, bufferSize, &bytesRead);
            if (hr >= 0)
            {
                unsigned char fill = m_pWaveFile->m_pwfx->wBitsPerSample != 8 ? 0 : 128;
                if (bytesRead == 0)
                {
                    memset(buffer, fill, bufferSize);
                    pDSB->Unlock(buffer, bufferSize, 0, 0);
                    return 0;
                }
                if (bytesRead >= bufferSize)
                {
                    pDSB->Unlock(buffer, bufferSize, 0, 0);
                    return 0;
                }
                if (!bRepeatWav)
                {
                    memset(buffer + bytesRead, fill, bufferSize - bytesRead);
                    pDSB->Unlock(buffer, bufferSize, 0, 0);
                    return 0;
                }
                DWORD total = bytesRead;
                while (true)
                {
                    hr = m_pWaveFile->ResetFile();
                    if (hr < 0)
                        break;
                    hr = m_pWaveFile->Read(buffer + total, bufferSize - total, &bytesRead);
                    if (hr < 0)
                        break;
                    total += bytesRead;
                    if (total >= bufferSize)
                    {
                        pDSB->Unlock(buffer, bufferSize, 0, 0);
                        return 0;
                    }
                }
                return hr;
            }
        }
    }
    return hr;
}

// FUNCTION: CHESS 0x01048df3
long CSound::Play(DWORD dwPriority, DWORD dwFlags, long lVolume, long lFrequency, long lPan)
{
    if (!m_apDSBuffer)
        return CO_E_NOTINITIALIZED;
    IDirectSoundBuffer* pDSB = GetFreeBuffer();
    if (!pDSB)
        return E_FAIL;
    int wasRestored = 0;
    long hr = RestoreBuffer(pDSB, &wasRestored);
    if (hr >= 0)
    {
        if (wasRestored)
        {
            hr = FillBufferWithSound(pDSB, 0);
            if (hr < 0)
                return hr;
        }
        if (m_dwCreationFlags & 0x80)
            pDSB->SetVolume(lVolume);
        if (lFrequency != -1 && (m_dwCreationFlags & 0x20))
            pDSB->SetFrequency(lFrequency);
        if (m_dwCreationFlags & 0x40)
            pDSB->SetPan(lPan);
        return pDSB->Play(0, dwPriority, dwFlags);
    }
    return hr;
}

// FUNCTION: CHESS 0x01048e87
CWaveFile::~CWaveFile()
{
    Close();
    if (!m_bIsReadingFromMemory)
    {
        operator delete(m_pwfx);
        m_pwfx = 0;
    }
}

// FUNCTION: CHESS 0x01048ea7
long CWaveFile::OpenFromMemory2(unsigned char* pbData, unsigned int ulDataSize)
{
    m_dwFlags = 1;
    m_bIsReadingFromMemory = FALSE;
    operator delete(m_pwfx);
    m_pwfx = 0;
    MMIOINFO mmioinfo;
    memset(&mmioinfo, 0, sizeof(mmioinfo));
    mmioinfo.pchBuffer = reinterpret_cast<HPSTR>(pbData);
    mmioinfo.cchBuffer = ulDataSize;
    mmioinfo.fccIOProc = 0x204D454D;
    m_hmmio = mmioOpenW(0, &mmioinfo, 0);
    if (!m_hmmio)
        return E_FAIL;
    long readResult = ReadMMIO();
    if (readResult < 0)
    {
        mmioClose(m_hmmio, 0);
        return readResult;
    }
    long result = ResetFile();
    if (result >= 0)
        m_dwSize = m_ck.cksize;
    return result;
}

// FUNCTION: CHESS 0x01048f5c
CSound::CSound(IDirectSoundBuffer** apDSBuffer, DWORD dwDSBufferSize, DWORD dwNumBuffers, CWaveFile* pWaveFile,
               DWORD dwCreationFlags)
{
    if (dwNumBuffers)
    {
        m_apDSBuffer = new IDirectSoundBuffer*[dwNumBuffers];
        if (m_apDSBuffer)
        {
            for (DWORD i = 0; i < dwNumBuffers; ++i)
                m_apDSBuffer[i] = apDSBuffer[i];
            m_dwDSBufferSize = dwDSBufferSize;
            m_pWaveFile = pWaveFile;
            m_dwCreationFlags = dwCreationFlags;
            m_dwNumBuffers = dwNumBuffers;
            FillBufferWithSound(m_apDSBuffer[0], 0);
        }
    }
}

// FUNCTION: CHESS 0x01048fd2
CSound::~CSound()
{
    for (DWORD i = 0; i < m_dwNumBuffers; ++i)
    {
        if (m_apDSBuffer[i])
        {
            m_apDSBuffer[i]->Release();
            m_apDSBuffer[i] = 0;
        }
    }
    delete[] m_apDSBuffer;
    CWaveFile* wave = m_pWaveFile;
    m_apDSBuffer = 0;
    if (wave)
        delete wave;
    m_pWaveFile = 0;
}

// FUNCTION: CHESS 0x01049027
long CSoundManager::CreateFromMemory2(CSound** ppSound, unsigned char* pbData, unsigned int ulDataSize,
                                      DWORD dwCreationFlags, GUID guid3DAlgorithm, DWORD dwNumBuffers)
{
    long result = 0;
    if (!m_pDSound)
        return CO_E_NOTINITIALIZED;
    if (!pbData || !ulDataSize || !ppSound || !dwNumBuffers)
        return E_INVALIDARG;
    IDirectSoundBuffer** apDSBuffer = new IDirectSoundBuffer*[dwNumBuffers];
    if (!apDSBuffer)
    {
        return E_OUTOFMEMORY;
    }
    CWaveFile* wave = new CWaveFile;
    if (!wave)
    {
        delete[] apDSBuffer;
        return E_OUTOFMEMORY;
    }
    wave->OpenFromMemory2(pbData, ulDataSize);
    DWORD bufferSize = wave->m_dwSize;
    if (!bufferSize)
    {
        delete wave;
        delete[] apDSBuffer;
        return E_FAIL;
    }
    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DSBUFFERDESC);
    desc.dwFlags = dwCreationFlags;
    desc.dwBufferBytes = bufferSize;
    desc.lpwfxFormat = wave->m_pwfx;
    desc.guid3DAlgorithm = guid3DAlgorithm;
    long hr = m_pDSound->CreateSoundBuffer(&desc, apDSBuffer, 0);
    if (hr == 0x0878000A)
        result = hr;
    if (hr < 0)
    {
        delete wave;
        delete[] apDSBuffer;
        return hr;
    }
    unsigned int created = 1;
    if (dwCreationFlags & 0x200)
    {
        for (DWORD i = 1; i < dwNumBuffers; ++i)
        {
            hr = m_pDSound->CreateSoundBuffer(&desc, &apDSBuffer[i], 0);
            if (hr < 0)
            {
                delete wave;
                delete[] apDSBuffer;
                return hr;
            }
            ++created;
        }
    }
    else
    {
        for (DWORD i = 1; i < dwNumBuffers; ++i)
        {
            hr = m_pDSound->DuplicateSoundBuffer(apDSBuffer[0], &apDSBuffer[i]);
            if (hr < 0)
            {
                delete wave;
                delete[] apDSBuffer;
                return hr;
            }
            ++created;
        }
    }
    CSound* sound = new CSound(apDSBuffer, bufferSize, dwNumBuffers, wave, dwCreationFlags);
    *ppSound = sound;
    delete[] apDSBuffer;
    return result;
}
