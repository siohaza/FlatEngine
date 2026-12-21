#include "camera.h"
#include <math.h>

// FUNCTION: CHESS 0x0102f9f3
CameraAgent::CameraAgent()
{
    m_animationRemaining = 0.0f;
    m_whiteSide = true;
    m_returnToNeutral = true;
    m_animationSpeed = 0.7f;
    m_uprightKeyboard = false;
    m_animating = false;
    m_animationDuration = 0.0f;
    m_azimuthVelocity = 0.0f;
    m_altitudeVelocity = 0.0f;
    m_altitude = 0.94247788f;
    m_azimuth = 4.712389f;
}

// FUNCTION: CHESS 0x0102fa2f
void CameraAgent::SetCameraDecayVelocity(float decayAzimuth, float decayAltitude, float azimuth, float altitude)
{
    m_azimuthVelocity = decayAzimuth;
    m_altitudeVelocity = decayAltitude;
    m_azimuth = azimuth;
    m_altitude = altitude;
}

// FUNCTION: CHESS 0x0102fa50
bool CameraAgent::SetReturnToNeutral(bool returnToNeutral)
{
    bool wasReturning = m_returnToNeutral;
    m_returnToNeutral = returnToNeutral;
    return wasReturning != returnToNeutral;
}

// FUNCTION: CHESS 0x0102fa6b
float CameraAgent::ClampAzimuth(float azimuth)
{
    if (azimuth < 0.0f)
        return azimuth + 6.2831855f;
    if (azimuth > 6.2831855f)
        return azimuth - 6.2831855f;
    return azimuth;
}

// FUNCTION: CHESS 0x0102faad
float CameraAgent::ClampAltitude(float altitude)
{
    if (altitude > 1.2566371f)
        return 1.2566371f;
    if (altitude < 0.31415927f)
        return 0.31415927f;
    return altitude;
}

// FUNCTION: CHESS 0x0102fadd
void CameraAgent::SetCurrentCameraPosition(float azimuth, float altitude)
{
    m_azimuth = azimuth;
    m_altitude = altitude;
}

// FUNCTION: CHESS 0x0102faf2
void CameraAgent::CancelCameraAnimation()
{
    m_animating = false;
    m_animationRemaining = 0.0f;
    m_animationDelay = 0.0f;
}

// FUNCTION: CHESS 0x0102fafe
void CameraAgent::FinishCameraAnimation()
{
    float neutralAzimuth = m_whiteSide ? 4.712389f : 1.5707964f;
    m_azimuth = neutralAzimuth;
    m_animating = false;
    m_targetAzimuth = neutralAzimuth;
    m_uprightKeyboard = false;
    m_slideAzimuth = neutralAzimuth;
    m_altitude = 0.94247788f;
    m_targetAltitude = 0.94247788f;
    m_slideAltitude = 0.94247788f;
    m_animationRemaining = 0.001f;
    m_animationDelay = 0.0f;
}

// FUNCTION: CHESS 0x0102fb3f
void CameraAgent::StartCameraSlide()
{
    float azimuth = m_azimuth;
    m_animating = true;
    m_slideAzimuth = azimuth;
    m_slideAltitude = m_altitude;
}

// FUNCTION: CHESS 0x0102fb50
bool CameraAgent::IsAtNeutral()
{
    float azimuth;
    if (m_whiteSide)
        azimuth = 4.712389f;
    else
        azimuth = 1.5707964f;
    return m_azimuth == azimuth && m_altitude == 0.94247788f;
}

// FUNCTION: CHESS 0x0102fb96
void CameraAgent::RecalculateDuration(float speed)
{
    m_animationSpeed = speed;
    float altitudeDelta = fabs(m_slideAltitude - m_targetAltitude);
    float azimuthDelta = fabs(m_targetAzimuth - m_slideAzimuth);
    float duration = (altitudeDelta + azimuthDelta) * speed / 3.14159274f + 0.2f;
    m_animationRemaining = duration;
    m_animationDuration = duration;
}

// FUNCTION: CHESS 0x0102fbec
void CameraAgent::StartCameraAnimation(float delay, float speed)
{
    if (m_animating)
        return;
    m_animationDelay = delay;
    m_slideAzimuth = m_azimuth;
    m_slideAltitude = m_altitude;
    float neutralAzimuth = m_whiteSide ? 4.712389f : 1.5707964f;
    m_targetAzimuth = neutralAzimuth;
    m_targetAltitude = 0.94247788f;
    RecalculateDuration(speed);
    m_animating = true;
}

// FUNCTION: CHESS 0x0102fc42
bool CameraAgent::UpdateCameraPosition(float deltaTime, float* azimuth, float* altitude)
{
    if (m_animationDelay <= 0.0f && m_animationRemaining > 0.0f && m_animating)
    {
        m_azimuthVelocity = 0.0f;
        m_altitudeVelocity = 0.0f;
        float remaining = m_animationRemaining - deltaTime;
        m_animationRemaining = remaining;
        if (remaining > 0.0f)
        {
            float progress = remaining / m_animationDuration;
            float factor;
            if (progress <= 0.5f)
                factor = 1.0f - progress * (progress + progress);
            else
                factor = (1.0f - progress) * (1.0f - progress + 1.0f - progress);
            float inverse = 1.0f - factor;
            float currentAzimuth = m_targetAzimuth * factor + m_slideAzimuth * inverse;
            m_azimuth = currentAzimuth;
            *azimuth = currentAzimuth;
            float currentAltitude = inverse * m_slideAltitude + m_targetAltitude * factor;
            m_altitude = currentAltitude;
            *altitude = currentAltitude;
        }
        else
        {
            float targetAzimuth = m_targetAzimuth;
            if (targetAzimuth > 6.2831855f)
                targetAzimuth -= 6.2831855f;
            m_azimuth = targetAzimuth;
            *azimuth = targetAzimuth;
            float targetAltitude = m_targetAltitude;
            m_altitude = targetAltitude;
            *altitude = targetAltitude;
            m_animating = false;
        }
        return true;
    }

    float decayAzimuth = fabs(m_azimuthVelocity);
    if (decayAzimuth > 0.0f || fabs(m_altitudeVelocity) > 0.0f)
    {
        float damping = deltaTime * 12.0f;
        if (damping > 1.0f)
            damping = 1.0f;
        float keep = 1.0f - damping;
        m_azimuthVelocity = m_azimuthVelocity * keep;
        m_altitudeVelocity = m_altitudeVelocity * keep;
        if (fabs(m_azimuthVelocity) < 0.0049999999f)
            m_azimuthVelocity = 0.0f;
        if (fabs(m_altitudeVelocity) < 0.0049999999f)
            m_altitudeVelocity = 0.0f;
    }

    if (m_animationDelay > 0.0f ||
        (m_returnToNeutral && (fabs(m_azimuthVelocity) > 0.0f || fabs(m_altitudeVelocity) > 0.0f)))
    {
        float newAzimuth = ClampAzimuth(m_slideAzimuth - m_azimuthVelocity);
        m_slideAzimuth = newAzimuth;
        float newAltitude = ClampAltitude(m_slideAltitude + m_altitudeVelocity);
        m_slideAltitude = newAltitude;
        m_azimuth = newAzimuth;
        *azimuth = newAzimuth;
        float altitudeValue = m_slideAltitude;
        m_altitude = altitudeValue;
        *altitude = altitudeValue;
        if (m_animationDelay <= 0.0f)
            return true;
        m_animationDelay -= deltaTime;
        if (m_animationDelay > 0.0f)
            return true;
        float targetAzimuth = m_slideAzimuth;
        if (m_whiteSide)
        {
            if (targetAzimuth < 1.5707964f)
                m_targetAzimuth -= 6.2831855f;
        }
        else if (targetAzimuth > 4.712389f)
        {
            m_targetAzimuth += 6.2831855f;
        }
        RecalculateDuration(m_animationSpeed);
        return true;
    }

    bool wasNotMoving = m_uprightKeyboard == false;
    m_animating = false;
    if (!wasNotMoving)
    {
        SetReturnToNeutral(false);
        m_uprightKeyboard = false;
    }
    return false;
}
