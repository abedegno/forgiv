// cflags: -Ooff
#include <string.h>
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_Sci.h"
#include "F2806x_Adc.h"
#include "F2806x_Gpio.h"
#include "F2806x_EPwm.h"
#include "F2806x_ECap.h"
#include "F2806x_Dma.h"
#include "F2806x_GlobalPrototypes.h"
#include "util.h"
#include "os.h"
#include "sci.h"
#include "init.h"
#include "boot.h"
#include "ram.h"

/* ebss-begin */
unsigned int var_CDBA = 0;
unsigned int var_CDBD = 0;
unsigned int var_CDBB = 0;
unsigned int var_CDB1 = 0;
unsigned int var_CDB0 = 0;
unsigned int var_CDB8 = 0;
unsigned int var_CDB2 = 0;
unsigned int var_CDAD = 0;
unsigned int var_CDAC = 0;
unsigned int var_CDAF = 0;
unsigned int var_CDAE = 0;
unsigned int var_CDB7 = 0;
unsigned int var_CDBC = 0;
unsigned int var_CDB9 = 0;
unsigned int var_CDB4 = 0;
unsigned int var_CDB3 = 0;
unsigned int var_CDB6 = 0;
unsigned int var_CDB5 = 0;
/* ebss-end */

extern void mppt_po_pv1(void);
extern void mppt_po_pv2(void);
extern void mppt_pv1(void);
extern void mppt_pv2(void);

/* 3EEFF2 */
void mppt_po_pv1(void)
{
    if (var_D052 > var_D054 + var_D05A) {
        if (var_CDBB == 3 || var_CDBB == 2) {
            var_CDB1 = var_CDBB;
            var_CDBB = 1;
        } else {
            var_CDB1 = var_CDBB;
            var_CDBB = 0;
        }
        if (var_CDBB == 0) {
            var_D054 = var_D052;
        }
        var_CDB2 = 0;
    } else if (var_D052 + var_D05A < var_D054) {
        if (var_D052 + 90000.0f < var_D054 || var_CDBB == 3 || var_CDBB == 2) {
            var_CDB1 = var_CDBB;
            var_CDBB = 3;
        } else if (var_CDBB == 0 || var_CDBB == 1) {
            var_CDB1 = var_CDBB;
            var_CDBB = 2;
        }
        if (var_CDBB == 3) {
            var_D054 = var_D052;
        }
        var_CDB2 = 0;
    } else {
        var_CDB2++;
        if (var_CDB2 == 5) {
            var_CDB1 = var_CDBB;
            var_CDBB = 0;
            var_D054 = var_D052;
        } else if (var_CDB2 > 50) {
            var_CDB2 = 0;
            var_CDB1 = var_CDBB;
            var_CDBB = 3;
            var_D054 = var_D052;
        }
    }
    if (var_CDBB == 3) {
        if (var_D042 <= var_D04E) {
            var_D04E = var_D042;
            if (var_D042 < var_CFF2 - var_D05C) {
                var_D042 += var_D05C;
            } else {
                var_D042 = var_CFF2;
            }
        } else {
            var_D04E = var_D042;
            if (var_D042 > var_D05C + 1200.0f) {
                var_D042 = var_D042 - var_D05C;
            } else {
                var_D042 += var_D05C * 0.5f;
            }
        }
    } else if (var_CDBB == 0) {
        if (var_CDBB == (unsigned long)var_CDB1) {
            if (var_D042 < var_D04E) {
                var_D04E = var_D042;
                if (var_D042 < var_CFF2 - var_D05C * 0.5f) {
                    var_D042 += var_D05C * 0.5f;
                } else {
                    var_D042 = var_CFF2;
                }
            } else {
                var_D04E = var_D042;
                if (var_D042 > var_D05C * 0.5f + 1200.0f) {
                    var_D042 = var_D042 - var_D05C * 0.5f;
                } else {
                    var_D042 += var_D05C * 0.5f;
                }
            }
        } else if (var_D042 <= var_D04E) {
            var_D04E = var_D042;
            if (var_D042 > var_D05C + 1200.0f) {
                var_D042 = var_D042 - var_D05C;
            } else {
                var_D042 += var_D05C * 0.5f;
            }
        } else {
            var_D04E = var_D042;
            if (var_D042 < var_CFF2 - var_D05C) {
                var_D042 += var_D05C;
            } else {
                var_D042 = var_CFF2;
            }
        }
    }
}

/* 3EF16B */
void mppt_po_pv2(void)
{
    if (var_D056 > var_D058 + var_D05A) {
        if (var_CDB0 == 3 || var_CDB0 == 2) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 1;
        } else {
            var_CDB8 = var_CDB0;
            var_CDB0 = 0;
        }
        if (var_CDB0 == 0) {
            var_D058 = var_D056;
        }
        var_CDAD = 0;
    } else if (var_D056 + var_D05A < var_D058) {
        if (var_D056 + 90000.0f < var_D058 || var_CDB0 == 3 || var_CDB0 == 2) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 3;
        } else if (var_CDB0 == 0 || var_CDB0 == 1) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 2;
        }
        if (var_CDB0 == 3) {
            var_D058 = var_D056;
        }
        var_CDAD = 0;
    } else {
        var_CDAD++;
        if (var_CDAD == 5) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 0;
            var_D058 = var_D056;
        } else if (var_CDAD > 50) {
            var_CDAD = 0;
            var_CDB8 = var_CDB0;
            var_CDB0 = 3;
            var_D058 = var_D056;
        }
    }
    if (var_CDB0 == 3) {
        if (var_D044 <= var_D050) {
            var_D050 = var_D044;
            if (var_D044 < var_CFF0 - var_D05C) {
                var_D044 += var_D05C;
            } else {
                var_D044 = var_CFF0;
            }
        } else {
            var_D050 = var_D044;
            if (var_D044 > var_D05C + 1200.0f) {
                var_D044 = var_D044 - var_D05C;
            } else {
                var_D044 += var_D05C * 0.5f;
            }
        }
    } else if (var_CDB0 == 0) {
        if (var_CDB0 == (unsigned long)var_CDB8) {
            if (var_D044 < var_D050) {
                var_D050 = var_D044;
                if (var_D044 < var_CFF0 - var_D05C * 0.5f) {
                    var_D044 += var_D05C * 0.5f;
                } else {
                    var_D044 = var_CFF0;
                }
            } else {
                var_D050 = var_D044;
                if (var_D044 > var_D05C * 0.5f + 1200.0f) {
                    var_D044 = var_D044 - var_D05C * 0.5f;
                } else {
                    var_D044 += var_D05C * 0.5f;
                }
            }
        } else if (var_D044 <= var_D050) {
            var_D050 = var_D044;
            if (var_D044 > var_D05C + 1200.0f) {
                var_D044 = var_D044 - var_D05C;
            } else {
                var_D044 += var_D05C * 0.5f;
            }
        } else {
            var_D050 = var_D044;
            if (var_D044 < var_CFF0 - var_D05C) {
                var_D044 += var_D05C;
            } else {
                var_D044 = var_CFF0;
            }
        }
    }
}

/* 3EF2E4 */
void mppt_pv1(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (var_CFC8 == 1 || var_CFC8 == 2) {
        if (!(var_CFFE.all & 0x10)) {
            if (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1) {
if (var_CDBA++ > 30) {
                    var_CFFE.bit.b4 = 1;
                    var_CDBA = 0;
                    var_D054 = 0.0f;
                    var_D052 = 0.0f;
                    var_D0C0 = 0.0f;
                    var_D060 = 0;
                    var_D04E = var_D042;
                    var_D042 = var_D084 - 20.0f;
                    var_CFFE.bit.b8 = 1;
                    var_D05E = 50;
                }
            }
        } else {
            if (var_CFFE.bit.b0 == 1) {
                var_D04E = var_D042;
                var_CDAC++;
                if (var_CDAC > 5) {
                    var_D042 = var_D04E + 1.0f;
                    var_CDAC = 0;
                }
            } else {
                var_CDAC = 0;
                if (var_D060 < 100) {
                    var_D060++;
                    if (var_D060 > 50) {
                        if (var_D729 == 4) {
                            var_D052 += var_D0A6;
                        } else {
                            var_D052 += var_D0A8;
                        }
                    }
                } else {
                    loc2 = var_D052 * 0.02f;
                    if (var_D729 == 4) {
                        loc0 = 60000.0f;
                    } else {
                        loc0 = 20000.0f;
                    }
                    if (loc2 < loc0) {
                        var_CDAF++;
                    } else {
                        var_CDAF = 0;
                    }
                    if (var_CDAF > 160) {
                        var_D040 = 1;
                        var_CDAF = 0;
                    }
                    if (var_CFFE.bit.b8 == 1) {
                        var_D04E = var_D042;
                        var_D042 = var_D04E - 20.0f;
                        if (var_D05E != 0) {
                            var_D05E--;
                        }
                        if (var_D042 < var_D04A || var_D042 <= 1200.0f || var_D05E == 0) {
                            var_CFFE.bit.b8 = 0;
                        }
                    } else {
                        mppt_po_pv1();
                    }
                    var_D060 = 0;
                    var_D052 = 0.0f;
                }
            }
            if (var_D042 > var_D084 + 200.0f) {
                var_CDAE++;
                if (var_CDAE > 250) {
                    var_CFFE.bit.b3 = 1;
                    var_CDAE = 250;
                }
            } else {
                var_CDAE = 0;
            }
            if (var_D042 < var_D084 - 200.0f) {
                var_CDB7++;
                if (var_CDB7 > 250) {
                    var_CFFE.bit.b3 = 1;
                    var_CDB7 = 250;
                }
            } else {
                var_CDB7 = 0;
            }
            if (var_CFFE.bit.b3 == 1) {
                var_D042 = var_D084 - 25.0f;
                rate_limit(&var_D042, var_D04E, 25.0f, -25.0f);
                var_D04E = var_D042;
                if (fabsf(var_D042 - var_D084) <= 25.0f) {
                    var_CFFE.bit.b3 = 0;
                }
            }
        }
    }
    limitf(&var_D042, var_CFF2, 1200.0f);
}

/* 3EF464 */
void mppt_pv2(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    if (var_CFC8 == 1 || var_CFC8 == 2) {
        if (!(var_CFFE.all & 0x20)) {
            if (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1) {
                var_CDBD++;
                if (var_CDBD > 30) {
                    var_CFFE.bit.b5 = 1;
                    var_CDBD = 0;
                    var_D058 = 0.0f;
                    var_D056 = 0.0f;
                    var_D116 = 0.0f;
                    var_D061 = 0;
                    var_D050 = var_D044;
                    var_D044 = var_D086 - 20.0f;
                    var_CFFE.bit.b9 = 1;
                    var_D05F = 50;
                }
            }
        } else {
            if (var_D729 != 4) {
                if (var_CFFE.bit.b1 == 1) {
                    var_D050 = var_D044;
                    var_CDBC++;
                    if (var_CDBC > 5) {
                        var_D044 = var_D050 + 1.0f;
                        var_CDBC = 0;
                    }
                } else {
                    var_CDBC = 0;
                    if (var_D061 < 100) {
                        var_D061++;
                        if (var_D061 > 50) {
                            var_D056 += var_D0AA;
                        }
                    } else {
                        loc2 = var_D056 * 0.02f;
                        loc0 = 20000.0f;
                        if (loc2 < loc0) {
                            var_CDB9++;
                            if (var_CDB9 > 160) {
                                var_D040 = 1;
                                var_CDB9 = 0;
                            }
                        } else {
                            var_CDB9 = 0;
                        }
                        if (var_CFFE.bit.b9 == 1) {
                            var_D050 = var_D044;
                            var_D044 = var_D050 - 20.0f;
                            if (var_D05F != 0) {
                                var_D05F--;
                            }
                            if (var_D044 < var_D04C || var_D044 <= 1200.0f || var_D05F == 0) {
                                var_CFFE.bit.b9 = 0;
                            }
                        } else {
                            mppt_po_pv2();
                        }
                        var_D061 = 0;
                        var_D056 = 0.0f;
                    }
                }
            } else {
                var_D050 = var_D044;
                var_D044 = var_D042;
            }
            if (var_D044 > var_D086 + 200.0f) {
                var_CDB4++;
                if (var_CDB4 > 250) {
                    var_CDB4 = 250;
                    var_CFFE.bit.b7 = 1;
                }
            } else {
                var_CDB4 = 0;
            }
            if (var_D044 < var_D086 - 200.0f) {
                var_CDB3++;
                if (var_CDB3 > 250) {
                    var_CDB3 = 250;
                    var_CFFE.bit.b7 = 1;
                }
            } else {
                var_CDB3 = 0;
            }
            if (var_CFFE.bit.b7 == 1) {
                var_D044 = var_D086 - 25.0f;
                rate_limit(&var_D044, var_D050, 25.0f, -25.0f);
                var_D050 = var_D044;
                if (fabsf(var_D044 - var_D086) <= 25.0f) {
                    var_CFFE.bit.b7 = 0;
                }
            }
        }
    }
    limitf(&var_D044, var_CFF0, 1200.0f);
}
