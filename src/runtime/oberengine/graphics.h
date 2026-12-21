#pragma once
#include <windows.h>
#include "../../purbleplace/engine.h"

namespace OberEngine
{

class Graphics
{
  public:
    Graphics();
    ~Graphics();
    bool Initialize(const DisplaySettings& settings);
    RenderManager renderer;

  private:
    Graphics(const Graphics&);
    Graphics& operator=(const Graphics&);
    DisplaySettings display;
    HMODULE rasterizer;
    ULONG_PTR imageToken;
};

}
