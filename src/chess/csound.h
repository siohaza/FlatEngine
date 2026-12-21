#pragma once

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

class CWaveFile
{
    friend class CSound;
    friend class CSoundManager;

  public:
    CWaveFile();
    ~CWaveFile();
    long OpenFromMemory2(unsigned char* pbData, unsigned int ulDataSize);
    long ResetFile();
    long Read(unsigned char* pbData, unsigned long cbData, unsigned long* pcbRead);
    long Close();

  private:
    long ReadMMIO();

    WAVEFORMATEX* m_pwfx;
    HMMIO m_hmmio;
    MMCKINFO m_ck;
    MMCKINFO m_ckRiff;
    DWORD m_dwSize;
    MMIOINFO m_mmioinfoOut;
    DWORD m_dwFlags;
    BOOL m_bIsReadingFromMemory;
    unsigned char* m_pbData;
    unsigned char* m_pbDataCur;
    ULONG m_ulDataSize;
    char* m_pResourceBuffer;
};

class CSound
{
  public:
    CSound(IDirectSoundBuffer** apDSBuffer, DWORD dwDSBufferSize, DWORD dwNumBuffers, CWaveFile* pWaveFile,
           DWORD dwCreationFlags);
    virtual ~CSound();
    long Play(DWORD dwPriority, DWORD dwFlags, long lVolume, long lFrequency, long lPan);

  protected:
    long RestoreBuffer(IDirectSoundBuffer* pDSBuffer, int* pbWasRestored);
    IDirectSoundBuffer* GetFreeBuffer();
    long FillBufferWithSound(IDirectSoundBuffer* pDSB, int bRepeatWav);

    IDirectSoundBuffer** m_apDSBuffer;
    DWORD m_dwDSBufferSize;
    CWaveFile* m_pWaveFile;
    DWORD m_dwNumBuffers;
    DWORD m_dwCreationFlags;
};

class CSoundManager
{
    friend class Game;
    friend INT_PTR CALLBACK OptionsDialogProc(HWND, UINT, WPARAM, LPARAM);

  public:
    CSoundManager();
    ~CSoundManager();
    long Initialize(HWND hWnd, DWORD dwCoopLevel);
    long CreateFromMemory2(CSound** ppSound, unsigned char* pbData, unsigned int ulDataSize, DWORD dwCreationFlags,
                           GUID guid3DAlgorithm, DWORD dwNumBuffers);

  private:
    IDirectSound8* m_pDSound;
};
