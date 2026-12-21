#include "inkball.h"

// FUNCTION: INKBALL 0x0100c52d
template <class TYPE, class ARG_TYPE> long CMFCArray<TYPE, ARG_TYPE>::SetSize(int nNewSize, int nGrowBy)
{
    long result = 0;
    if (nNewSize < 0)
        return E_INVALIDARG;
    if (nGrowBy < -1)
        return E_INVALIDARG;
    if (nGrowBy != -1)
        m_nGrowBy = nGrowBy;
    if (nNewSize == 0)
    {
        if (m_pData)
        {
            operator delete[](m_pData);
            m_pData = 0;
        }
        m_nMaxSize = 0;
        m_nSize = 0;
    }
    else if (!m_pData)
    {
        TYPE* pNew = static_cast<TYPE*>(operator new[](nNewSize * sizeof(TYPE)));
        if (pNew)
        {
            m_pData = pNew;
            ConstructElements(pNew, nNewSize);
            m_nMaxSize = nNewSize;
            m_nSize = nNewSize;
        }
        else
        {
            result = E_OUTOFMEMORY;
        }
    }
    else
    {
        int oldMax = m_nMaxSize;
        if (nNewSize <= oldMax)
        {
            int oldSize = m_nSize;
            if (nNewSize > oldSize)
                ConstructElements(&m_pData[oldSize], nNewSize - oldSize);
            m_nSize = nNewSize;
        }
        else
        {
            int growBy = m_nGrowBy;
            if (growBy == 0)
            {
                int computed = m_nSize / 8;
                if (computed < 4)
                    computed = 4;
                else if (computed > 1024)
                    computed = 1024;
                growBy = computed;
            }
            int newMax;
            if (nNewSize < oldMax + growBy)
                newMax = oldMax + growBy;
            else
                newMax = nNewSize;
            if (newMax >= m_nSize)
            {
                TYPE* pNew = static_cast<TYPE*>(operator new[](newMax * sizeof(TYPE)));
                if (pNew)
                {
                    memcpy(pNew, m_pData, m_nSize * sizeof(TYPE));
                    ConstructElements(&pNew[m_nSize], nNewSize - m_nSize);
                    operator delete[](m_pData);
                    m_pData = pNew;
                    m_nSize = nNewSize;
                    m_nMaxSize = newMax;
                }
                else
                {
                    result = E_OUTOFMEMORY;
                }
            }
            else
            {
                result = E_OUTOFMEMORY;
            }
        }
    }
    return result;
}

// FUNCTION: INKBALL 0x0100c663
template <class TYPE, class ARG_TYPE> long CMFCArray<TYPE, ARG_TYPE>::SetAtGrow(int nIndex, ARG_TYPE newElement)
{
    long result = 0;
    if (nIndex < 0)
        return E_INVALIDARG;
    if (nIndex < m_nSize || (result = SetSize(nIndex + 1, -1)) >= 0)
        m_pData[nIndex] = newElement;
    return result;
}

template class CMFCArray<CTabletContextInfo, CTabletContextInfo&>;
