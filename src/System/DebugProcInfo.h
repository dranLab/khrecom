#ifndef SYSTEM_DEBUGPROCINFO_H
#define SYSTEM_DEBUGPROCINFO_H

#include "khtypes.h"

class CDebugProcInfo {
public:
    static void initialize();
    static void finalize();
    static void dispProcInfo();
    static void changeProcCounterColor(BYTE r, BYTE g, BYTE b);
    static void dispPadInfo();
};

#endif /* SYSTEM_DEBUGPROCINFO_H */
