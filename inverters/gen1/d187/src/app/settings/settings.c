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

extern void rating_apply(void);

/* 3EFCE2 */
void settings_defaults(void)
{
    var_D643 = 1200;
    var_D693 = 24;
    var_D691 = 100;
    var_D690 = 100;
    var_D668 = 2520;
    var_D685 = 255;
    var_D689 = 20000;
    var_D686 = 255;
    var_D68A = 20000;
    var_D687 = 255;
    var_D68B = 20000;
    var_D688 = 255;
    var_D68C = 20000;
    var_D699 = 2484;
    var_D69A = 2530;
    var_D697 = 2116;
    var_D698 = 2070;
    var_D648 = 1024;
    var_D649 = 1024;
    var_D64A = 1024;
    var_D64B = 1024;
    var_D64C = 1024;
    var_D64D = 1024;
    var_D64E = 1024;
    var_D64F = 1024;
    var_D650 = 1024;
    var_D651 = 1024;
    var_D652 = 1024;
    var_D653 = 1024;
    var_D659 = 1024;
    var_D654 = 1024;
    var_D655 = 1024;
    var_D656 = 1024;
    var_D657 = 1024;
    var_D658 = 1024;
    var_D644 = 0;
    var_D669 = 1100;
    var_D65C = 2620;
    var_D65D = 1860;
    var_D65E = 2640;
    var_D65F = 1850;
    var_D660 = 5151;
    var_D661 = 4750;
    var_D662 = 5200;
    var_D663 = 4500;
    var_D66B = 50;
    var_D66C = 50;
    var_D66D = 5;
    var_D66E = 5;
    var_D66F = 50;
    var_D670 = 50;
    var_D671 = 5;
    var_D672 = 5;
    var_D673 = 150;
    var_D675 = 150;
    var_D680 = 1000;
    var_D694 = 1000;
    var_D67B = 10;
    var_D67A = 0;
    var_D67C = 5010;
    var_D684 = 150;
    var_D646 = 438;
    var_D695 = 1150;
    var_D696 = 2760;
}

extern void preset_none(void);
extern void preset_2kw(void);
extern void preset_3kw(void);
extern void preset_3k6w(void);
extern void preset_4k6w(void);
extern void preset_5kw(void);

/* One preset for each rating code (var_D731); the codes with no rating share preset_none. */
void (*const rating_preset_tbl[9])(void) = {
    preset_none, preset_2kw, preset_3kw, preset_3k6w, preset_4k6w,
    preset_5kw, preset_none, preset_none, preset_none,
};

/* 3EFD82 */
void rating_apply(void)
{
    if (var_D731 != 0) {
        var_CF97.bit.b10 = 0;
    } else {
        var_CF97.bit.b10 = 1;
    }
    limitu(&var_D731, 6, 1);
    if (var_D601.bit.b2 == 1 && var_D645 == 0) {
        var_D70B = var_D65B * 50;
        if (var_CE80 != 0) {
            var_D70B = 1500;
        }
    } else {
        var_D70B = var_D65A * 50;
    }
    limitu(&var_D70B, 30000, 1500);
    (*rating_preset_tbl[var_D731])();
}
