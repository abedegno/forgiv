// cflags: -Ooff
/* TI's MemCopy: copies SourceAddr..SourceEndAddr to DestAddr. */
#include "F2806x_Device.h"

/* TI's: copies the words from SourceAddr up to SourceEndAddr to DestAddr. */
void MemCopy(Uint16 *SourceAddr, Uint16* SourceEndAddr, Uint16* DestAddr)
{
    while(SourceAddr < SourceEndAddr)
    {
       *DestAddr++ = *SourceAddr++;
    }
    return;
}
