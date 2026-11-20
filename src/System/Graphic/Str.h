#ifndef SYSTEM_GRAPHIC_STR_H
#define SYSTEM_GRAPHIC_STR_H

#include <string.h>
#include "khtypes.h"
#include "System/MainApp.h"
#include "System/Graphic/StrPrim.h"

/* The original's System/Graphic/Str.h (no ref file; the classes are in the ref's lost+found): FONTTABLE, CStr and
 * CString, whose type stabs follow CStrPrim/CFnt in all 141 includers. Only line 43 is known: the line that first
 * needs CFnt's implicit destructor (ref order puts ~CStr there). No CStr/CString function is emitted anywhere, so
 * bodies are written only where the includers' .rodata shows them: the four assert strings, in this order, are the
 * two operator= and the two operator+= (the stab's order of overloads: CString& first); what follows each assert
 * is a guess (strcpy/strcat), parameter names only where the strings show them. */
#line 1 "System/Graphic/Str.h"
#line 20
struct FONTTABLE {
    BYTE u;
    BYTE v;
    BYTE w;
    BYTE h;
    SBYTE p0;
    SBYTE p1;
    SBYTE p2;
    SBYTE p3;
};

#line 37
class CStr : public CFnt {
public:
    CStr();
    CStr(INT, INT, const G_RGBA*, INT, const CHAR*, UINT, INT);


    virtual ~CStr() {}
    LPCSTR getText();
};

class CString : public CStr {
private:
    char m_szBuff[256];

public:
    CString();
    CString(const char* inString);
    CString(const CString& inString);
    CString(INT, INT, const G_RGBA*, INT, UINT, INT);
    CString(const char* inString, INT, INT, const G_RGBA*, INT, UINT, INT);
    CString(const CString& inString, INT, INT, const G_RGBA*, INT, const char*, UINT, INT);
    virtual ~CString();
    CString& operator=(const CString& inString) {
        KH_DEBUG(if (!(strlen(inString.m_szBuff) <= 255)) AssertApp(__FILE__, __LINE__, "strlen(inString.m_szBuff) <= 255", 0);)
        strcpy(m_szBuff, inString.m_szBuff);
        return *this;
    }
    CString& operator=(const char* inString) {
        KH_DEBUG(if (!(strlen(inString) <= 255)) AssertApp(__FILE__, __LINE__, "strlen(inString) <= 255", 0);)
        strcpy(m_szBuff, inString);
        return *this;
    }
    CString& operator+=(const CString& inString) {
        KH_DEBUG(if (!(strlen(m_szBuff) + strlen(inString.m_szBuff) <= 255)) AssertApp(__FILE__, __LINE__, "strlen(m_szBuff) + strlen(inString.m_szBuff) <= 255", 0);)
        strcat(m_szBuff, inString.m_szBuff);
        return *this;
    }
    CString& operator+=(const char* inString) {
        KH_DEBUG(if (!(strlen(m_szBuff) + strlen(inString) <= 255)) AssertApp(__FILE__, __LINE__, "strlen(m_szBuff) + strlen(inString) <= 255", 0);)
        strcat(m_szBuff, inString);
        return *this;
    }
    INT operator==(const char* inString);
    INT operator==(const CString& inString);
    INT compare(const char* inString);
    INT compare(const CString& inString);
    INT size() const;
    void erase(INT);
    void erase(INT, INT);
};

#endif /* SYSTEM_GRAPHIC_STR_H */
