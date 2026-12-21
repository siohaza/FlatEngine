#pragma once
#include <windows.h>

class XmlNode;
__declspec(noinline) int __stdcall DeleteSpecialFolderFile(const wchar_t* fileName, unsigned long csidl);
__declspec(noinline) HANDLE __stdcall CreateSpecialFolderFile(const wchar_t* fileName, bool create, unsigned long csidl,
                                                              bool backup, int mode);
__declspec(noinline) int __stdcall CloseSpecialFolderFile(HANDLE handle, unsigned long csidl, bool backup);
__declspec(noinline) int __stdcall ReadSpecialFolderFileRichGameHeader(HANDLE handle);
__declspec(noinline) int __stdcall ReadSpecialFolderFile(HANDLE handle, void* buffer, unsigned long size,
                                                         unsigned long* read);

namespace XmlStash
{
bool __stdcall FileExists(const wchar_t* fileName, unsigned long csidl);
bool __stdcall RemoveFile(const wchar_t* fileName, unsigned long csidl);
XmlNode* __stdcall LoadXMLFile(const wchar_t* fileName, unsigned long csidl);
bool __stdcall SaveXMLFile(const wchar_t* fileName, XmlNode* node, unsigned long csidl, bool backup);
}
