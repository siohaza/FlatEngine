#pragma once
#include "containers.h"
#include "../runtime/oberlib/str.h"

class XmlNode;
class XmlManager;
extern XmlManager* g_pXmlManager;

struct TrackedXml;
struct HINSTANCE__;
struct IDirect3DTexture9;
struct IDirect3DDevice9;
struct SheetTexture;

class XmlManager
{
  public:
    XmlManager();
    ~XmlManager();
    bool OpenResources(const wchar_t* directory);
    XmlNode* GetXml(const wchar_t* path);
    SheetTexture* LoadSheet(IDirect3DDevice9& device, const wchar_t* path) const;
    bool LoadResourceBytes(const wchar_t* path, const unsigned char** data, unsigned int* size) const;
    void InvalidateXml(const wchar_t* path);

  private:
    XmlManager(const XmlManager&);
    XmlManager& operator=(const XmlManager&);
    XmlNode* Load(const wchar_t* path);
    Array<TrackedXml*> documents;
    HINSTANCE__* modules[2];
    struct CachedSheet;
    mutable CachedSheet* sheets;
};

class XmlNode
{
  public:
    struct XmlString
    {
        XmlString() : allocated(false), text(0) {}
        ~XmlString();
        void Cleanup();

        bool allocated;
        wchar_t* text;
        unsigned int length;
    };

    XmlNode();
    ~XmlNode();
    void Clear();
    void SetNodeName(const wchar_t* text);
    void SetNodeValue(const wchar_t* text);
    bool InsertNode(XmlNode* child, unsigned int index);
    unsigned int GetChildCount() const
    {
        return children.count;
    }
    const XmlNode* GetChild(unsigned int index) const;
    bool GetNodeName(wchar_t* out, unsigned int size) const;

    wchar_t* GetNodeName() const;
    bool GetNodeValue(wchar_t* out, unsigned int size) const;
    wchar_t* GetNodeValue() const;
    const XmlNode* XPathElementSearchSingle(const wchar_t* path) const;
    const XmlNode** XPathElementSearch(const wchar_t* path, unsigned int* count) const;
    int GetXmlInt(const wchar_t* path, int fallback) const;
    unsigned int GetXmlUInt(const wchar_t* path, unsigned int fallback) const;
    unsigned __int64 GetXmlUInt64(const wchar_t* path, unsigned __int64 fallback) const;
    float GetXmlFloat(const wchar_t* path, float fallback) const;
    unsigned int GetXmlHex(const wchar_t* path, unsigned int fallback) const;
    bool GetXmlBool(const wchar_t* path, bool fallback) const;
    bool GetXmlString(wchar_t* out, unsigned int size, const wchar_t* path) const;
    Str GetXmlStr(const wchar_t* path, Str fallback) const;
    wchar_t* GetXmlStringAlloc(const wchar_t* path) const;
    bool MatchName(const wchar_t* text) const;
    wchar_t* XPathAttributeSearchSingle(const wchar_t* path) const;
    bool LoadXml(const wchar_t* text, unsigned int length);
    bool LoadXmlRaw(const unsigned char* data, unsigned int size);
    void PrintToString(wchar_t** outText, unsigned int* outLength);

  protected:
    bool ParseXml(wchar_t* text, unsigned int length, unsigned int* consumed);
    bool ParseAttributes(wchar_t* tag, unsigned int length);
    bool FillTextNode(wchar_t* text, unsigned int length);
    unsigned int GetCloseLength(wchar_t* text, unsigned int length);
    bool GetName(wchar_t* text, unsigned int length);
    bool MatchName(const wchar_t* text, unsigned int length) const;

  private:
    SortedListW<XmlString*> attributes;
    Array<XmlNode*> children;
    bool emptyText;
    XmlString name;
    bool ownsBuffer;
    XmlString source;
    XmlString value;
    wchar_t* buffer;
    unsigned int bufferLength;
};
