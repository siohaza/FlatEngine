#pragma once

#include <windows.h>

struct IInkManager;

IInkManager* SoftwareInkManager();
bool SoftwareInkIsCapturing();
void SoftwareInkCancelCapture();
void SoftwareInkReset();
void SoftwareInkBeginStroke(int x, int y, HWND hwnd);
void SoftwareInkMoveStroke(int x, int y);
void SoftwareInkEndStroke(int x, int y);
