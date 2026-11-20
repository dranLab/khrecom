#ifndef SYSTEM_GRAPHIC_STRPRIM_H
#define SYSTEM_GRAPHIC_STRPRIM_H

#include "System/Graphic/Fnt.h"

/* The original's StrPrim.h: CStrPrim and CFnt (the .mdebug's StrPrim.h records hold CFnt's inlines; CFnt's type
 * stab is in the same 170 units as CStrPrim's), the inlines on the original's lines (line markers: CStrPrim() 38,
 * its constructor 47-48, ~CStrPrim 50, setFontType 55, getFontType 56; CFnt() 71, its constructor 80-81, setStyle
 * 83). Both constructors have the declarator and base initializer on one line, `{}` on the next (the base call and
 * the inlined argument setup carry 47/80, the return value 48, CFnt's vtable store 81). CFnt has no destructor of
 * its own: gcc gives the implicit one the class end (86) as its first line marker and the line that first needs it
 * (Str.h:43, where ~CStr is; DebugMenu.cpp:461 without Str.h) as its inlined base destructor's argument line. */
#line 36
class CStrPrim : public CFntM2 {
public:
    CStrPrim() {}
#line 47
    CStrPrim(INT nX, INT nY, const G_RGBA* pColor, INT nSize, const CHAR* pszText, UINT nStyle, INT nZ) : CFntM2(nX, nY, pColor, nSize, pszText, nStyle, nZ)
    {}

    virtual ~CStrPrim() {}
    virtual UINT getPacketSize() const;
    virtual INT getSize(G_XY& outSize, G_XY* pLineSize, INT* pNumCharcter) const;


    void setFontType(INT nType) { m_Style = (m_Style & ~0x1000) | (nType & 0x1000); }
    INT getFontType() const { return (m_Style & 0x1000) >> 12; }
private:
    virtual void makePkt();
};

#line 69
class CFnt : public CStrPrim {
public:
    CFnt() { setStyle(0); }
#line 80
    CFnt(INT nX, INT nY, const G_RGBA* pColor, INT nSize, const CHAR* pszText, UINT nStyle, INT nZ) : CStrPrim(nX, nY, pColor, nSize, pszText, nStyle | 0x8000, nZ)
    {}

    void setStyle(UINT nStyle) { m_Style = nStyle | 0x8000; }
    void deleteStyle(UINT nStyle);

};

#endif /* SYSTEM_GRAPHIC_STRPRIM_H */
