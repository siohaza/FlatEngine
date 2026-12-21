#pragma once

#include "str.h"
#include <d3d9.h>

struct FileMgrBuffer
{
    void* m_pData;
    unsigned int m_nSize;
    ~FileMgrBuffer()
    {
        operator delete(m_pData);
    }
};

class DllFileMgr
{
  public:
    DllFileMgr(bool fallbackToLooseFiles);
    ~DllFileMgr();
    bool Open(const Str& dllName, bool fallbackToLooseFiles, const wchar_t* extraPath);
    bool IsOpen() const;
    void Close();
    void DisableCache();
    bool GetResourceBuffer(const Str& name, FileMgrBuffer& buffer);
    void StartPreloadingResources();
    bool IsPreloadFinished(int wait);
    void KillPreload();

  private:
    HMODULE m_module;
    bool m_fallbackToLooseFiles;
    wchar_t m_extraPath[260];
};

template <class T> struct Singleton
{
    static T* s_Singleton;
};

template <class T> T* Singleton<T>::s_Singleton;

class TextureLoader
{
  public:
    static long __stdcall CreateTextureFromFileInMemory(IDirect3DDevice9* device, const void* data, unsigned int size,
                                                        IDirect3DTexture9** texture, unsigned int* width,
                                                        unsigned int* height);
    static long __stdcall CreateCubeTextureFromFileInMemory(IDirect3DDevice9* device, const void* data,
                                                            unsigned int size, IDirect3DCubeTexture9** texture,
                                                            unsigned int* width);
};
