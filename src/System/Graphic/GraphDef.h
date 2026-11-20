#ifndef SYSTEM_GRAPHIC_GRAPHDEF_H
#define SYSTEM_GRAPHIC_GRAPHDEF_H

#include "khtypes.h"

/* The original's System/Graphic/GraphDef.h (a .mdebug file record in MainApp.cpp and Fnt.cpp, reached through
 * Fnt.h: "System/Graphic/GraphDef.h" where Fnt.h was opened relative, the full path in Fnt.cpp). No ref file exists:
 * only the two inlines its line markers show are here, on their lines, and their names and parameter names are ours
 * (user decision 2026-11-20). 66 turns a screen x into a centred one (setScreenPosition's `addiu -0x100`), 67 a
 * screen y (`- SCREEN_HEIGHT / 2`, setScreenPosition and _halt). */
extern INT SCREEN_HEIGHT;

#line 66
inline INT toCenterX(INT x) { return x - 256; }
inline INT toCenterY(INT y) { return y - SCREEN_HEIGHT / 2; }

#endif /* SYSTEM_GRAPHIC_GRAPHDEF_H */
