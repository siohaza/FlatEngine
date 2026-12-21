#pragma once
#include <new>
#include "stringconstants.h"
#include "widgets.h"

namespace ConUI
{
extern const wchar_t loaderErrorFormat[];
extern const wchar_t baseNodeType[];
extern const wchar_t pathWidth[];
}

extern const double percentScale;

namespace D3DXTex
{
class CCodecYUV
{
  public:
    virtual void QuantizeColorKey();
};
}
#include "../runtime/oberlib/dialog.h"
#include "nodebase.h"
#include "engine.h"
#include "../runtime/oberlib/logging.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>
#include "serializabledata.h"
#include "audio.h"
#include "comfycakes.h"
#include "board.h"
#include "xmlnode.h"
#include <wchar.h>
#include <stdlib.h>
#include "handlers.h"
#include "buildapurble.h"
#include "tips.h"
#include "concentration.h"
#include "concentrationui.h"
#include "card.h"
#include "conrounddata.h"
#include <math.h>
#include <stdlib.h>

namespace SettingsXml
{
extern const wchar_t versionKey[];
extern const wchar_t versionPath[];
}

#pragma intrinsic(wcslen)

extern bool g_bDebugEnabled;
extern bool g_bIgnoreAnimComplete;
extern "C" float __stdcall _floorf(float value);
