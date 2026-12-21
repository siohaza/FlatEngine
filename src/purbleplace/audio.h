#pragma once

class Audio;
class XmlNode;
extern Audio* g_pAudio;

namespace GameAudio
{
void __stdcall CleanupGameAudio();
void __stdcall LoadGameAudio(const XmlNode* root, bool reload);
void __stdcall LoadGameAudio(bool load);
bool __stdcall ForceLoadResource(unsigned int id, bool resetTimer);
bool __stdcall PlaySoundProto(int soundId, bool loop, unsigned int* handle);
void __stdcall StopSound(int soundId, unsigned int bufferIndex);
void __stdcall StopAllSounds();
void __stdcall SetSoundVolume(int soundId, int volume, unsigned int bufferIndex);
void __stdcall SetMusicVolume(int soundId, int volume);
bool __stdcall Pin(unsigned int id);
void __stdcall Unpin(unsigned int id);
}
