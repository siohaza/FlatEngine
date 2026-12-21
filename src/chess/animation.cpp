#include "animation.h"
#include "dxut_shared.h"

#include <stdio.h>
#include <string.h>
extern "C" double __stdcall _floorf(float value);

// FUNCTION: CHESS 0x0102d9a8
Animation::Animation(const Str& source) : Str(source)
{
    m_frameCount = 0;
    m_translations = 0;
    m_rotations = 0;
}

// FUNCTION: CHESS 0x0102d9ca
Animation::~Animation()
{
    operator delete[](m_translations);
    m_translations = 0;
    operator delete[](m_rotations);
    m_rotations = 0;
}

// FUNCTION: CHESS 0x0102da0a
float Animation::GetLength()
{
    if (m_frameCount > 1)
        return (m_frameCount - 1) / 24.0;
    return 0.0;
}

// FUNCTION: CHESS 0x0102da31
int Animation::ReadInt(char** buffer, unsigned int* remaining) const
{
    int value = 0;
    char* start = *buffer;
    char* end = start;
    while (end < *buffer + *remaining && *end != '\r' && *end != '\n')
        ++end;
    int length = end - start;
    char* text = static_cast<char*>(operator new[](length + 1));
    if (text)
    {
        memcpy(text, *buffer, length);
        text[length] = 0;
        sscanf_s(text, "%d", &value);
        operator delete[](text);
        char* base = *buffer;
        unsigned int available = *remaining;
        char* limit = base + available;
        while (end < limit && (*end == '\r' || *end == '\n'))
            ++end;
        *remaining = available - static_cast<unsigned int>(end - base);
        *buffer = end;
    }
    return value;
}

// FUNCTION: CHESS 0x0102daf3
void Animation::GetTransformation(float time, D3DXQUATERNION& rotation, D3DXVECTOR3& translation)
{
    if (!m_frameCount || !m_translations || !m_rotations)
    {
        translation.x = 0.0f;
        translation.y = 0.0f;
        translation.z = 0.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 0.0f;
        rotation.w = 1.0f;
        return;
    }
    if (m_frameCount == 1)
    {
        translation = m_translations[0];
        rotation = m_rotations[0];
    }
    float length = GetLength();
    float clamped = length <= time ? length : time;
    if (clamped <= 0.0f)
    {
        time = 0.0f;
    }
    else if (length <= time)
    {
        time = length;
    }
    float frameF = time * 24.0f;
    int frame = static_cast<int>(_floorf(frameF));
    if (frame == m_frameCount)
        --frame;
    float frameTime = static_cast<float>(static_cast<double>(frame) * 0.0416666679084301);
    float frac = static_cast<float>((time - frameTime) / 0.0416666679084301);
    D3DXVECTOR3* t = &m_translations[frame];
    translation.x = (t[1].x - t[0].x) * frac + t[0].x;
    translation.y = (t[1].y - t[0].y) * frac + t[0].y;
    translation.z = (t[1].z - t[0].z) * frac + t[0].z;
    D3DXQuaternionSlerp(&rotation, &m_rotations[frame], &m_rotations[frame + 1], frac);
}

// FUNCTION: CHESS 0x0102dc59
D3DXVECTOR3 Animation::ReadVector3(char** buffer, unsigned int* remaining) const
{
    D3DXVECTOR3 value;
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    char* start = *buffer;
    char* end = start;
    while (end < start + *remaining && *end != '\r' && *end != '\n')
        ++end;
    size_t length = end - start;
    char* text = static_cast<char*>(operator new[](length + 1));
    if (text)
    {
        memcpy(text, *buffer, length);
        text[length] = 0;
        sscanf_s(text, "%f,%f,%f", &value.x, &value.y, &value.z);
        operator delete[](text);
        char* base = *buffer;
        unsigned int available = *remaining;
        char* limit = base + available;
        while (end < limit && (*end == '\r' || *end == '\n'))
            ++end;
        *remaining = available - static_cast<unsigned int>(end - base);
        *buffer = end;
    }
    return value;
}

// FUNCTION: CHESS 0x0102dd11
D3DXQUATERNION Animation::ReadQuaternion(char** buffer, unsigned int* remaining) const
{
    D3DXQUATERNION value;
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    value.w = 1.0f;
    char* start = *buffer;
    char* end = start;
    while (end < start + *remaining && *end != '\r' && *end != '\n')
        ++end;
    size_t length = end - start;
    char* text = static_cast<char*>(operator new[](length + 1));
    if (text)
    {
        memcpy(text, *buffer, length);
        text[length] = 0;
        sscanf_s(text, "%f,%f,%f,%f", &value.w, &value.x, &value.y, &value.z);
        value.w *= -1.0f;
        operator delete[](text);
        char* base = *buffer;
        unsigned int available = *remaining;
        char* limit = base + available;
        while (end < limit && (*end == '\r' || *end == '\n'))
            ++end;
        *remaining = available - static_cast<unsigned int>(end - base);
        *buffer = end;
    }
    return value;
}

// FUNCTION: CHESS 0x0102ddf0
long Animation::OnCreateDevice(IDirect3DDevice9* device)
{
    (void)device;
    if (!m_frameCount && !m_translations && !m_rotations)
    {
        FileMgrBuffer buffer;
        buffer.m_pData = 0;
        buffer.m_nSize = 0;
        Singleton<DllFileMgr>::s_Singleton->GetResourceBuffer(*this, buffer);
        if (buffer.m_pData)
        {
            char* data = static_cast<char*>(buffer.m_pData);
            unsigned int remaining = buffer.m_nSize;
            m_frameCount = ReadInt(&data, &remaining);
            if (m_frameCount <= 0)
            {
                m_frameCount = 0;
            }
            else
            {
                m_translations = static_cast<D3DXVECTOR3*>(operator new[](12 * m_frameCount));
                m_rotations = static_cast<D3DXQUATERNION*>(operator new[](16 * m_frameCount));
                if (m_translations && m_rotations)
                {
                    for (int i = 0; i < m_frameCount; ++i)
                        m_rotations[i] = ReadQuaternion(&data, &remaining);
                    for (int i = 0; i < m_frameCount; ++i)
                        m_translations[i] = ReadVector3(&data, &remaining);
                }
                else
                {
                    m_frameCount = 0;
                    operator delete(m_translations);
                    m_translations = 0;
                    operator delete(m_rotations);
                    m_rotations = 0;
                }
            }
        }
    }
    return 0;
}

void Animation::OnDestroyDevice() {}
