#pragma once

namespace ATL
{
template <class T> class CComPtr
{
  public:
    CComPtr() : p(0) {}
    ~CComPtr()
    {
        if (p)
            p->Release();
    }
    CComPtr& operator=(T* value)
    {
        if (p)
            p->Release();
        p = value;
        return *this;
    }
    T* operator->() const
    {
        return p;
    }
    operator T*() const
    {
        return p;
    }
    T** operator&()
    {
        return &p;
    }

    T* p;
};
}
