#pragma once
#include <windows.h>

class CameraAgent
{
    friend class Game;
    friend void __stdcall KeyboardProc(unsigned int, bool, bool, void*);
    friend void __stdcall MouseProc(bool, bool, bool, bool, bool, int, int, int, void*);
    friend void __stdcall OnFrameMove(double, float, void*);
    friend LRESULT __stdcall MsgProc(HWND, UINT, WPARAM, LPARAM, bool*, void*);

  public:
    CameraAgent();
    void SetCurrentCameraPosition(float azimuth, float altitude);
    void CancelCameraAnimation();
    void StartCameraSlide();
    bool IsAtNeutral();
    void SetCameraDecayVelocity(float decayAzimuth, float decayAltitude, float azimuth, float altitude);
    bool SetReturnToNeutral(bool returnToNeutral);
    float ClampAzimuth(float azimuth);
    float ClampAltitude(float altitude);
    void FinishCameraAnimation();
    void RecalculateDuration(float speed);
    void StartCameraAnimation(float delay, float speed);
    bool UpdateCameraPosition(float deltaTime, float* azimuth, float* altitude);

  private:
    float m_animationDelay;
    float m_animationRemaining;
    float m_animationSpeed;
    float m_animationDuration;
    float m_azimuth;
    float m_altitude;
    float m_targetAzimuth;
    float m_targetAltitude;
    float m_slideAzimuth;
    float m_slideAltitude;
    float m_azimuthVelocity;
    float m_altitudeVelocity;
    bool m_whiteSide;
    bool m_returnToNeutral;
    bool m_uprightKeyboard;
    bool m_animating;
};
