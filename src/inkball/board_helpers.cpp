#include "inkball.h"

// FUNCTION: INKBALL 0x01005e3d
void CBoardObject::GetCenterPoint(tagPOINT* point)
{
    Helpers::CLogBlock block("CBoardObject::GetCenterPoint", 0);
    int halfWidth = m_width >> 1;
    point->x = static_cast<int>(static_cast<double>(halfWidth) + m_x);
    point->y = static_cast<int>(static_cast<double>(m_height >> 1) + m_y);
}

// FUNCTION: INKBALL 0x01005e99
void CBoardObject::GetBoundingRect(tagRECT* rect)
{
    Helpers::CLogBlock block("CBoardObject::GetBoundingRect", 0);
    rect->left = static_cast<int>(m_x);
    rect->right = static_cast<int>(static_cast<double>(m_width) + m_x);
    rect->top = static_cast<int>(m_y);
    rect->bottom = static_cast<int>(static_cast<double>(m_height) + m_y);
}
