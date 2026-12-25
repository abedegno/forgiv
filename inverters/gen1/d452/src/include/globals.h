/* globals.h: takes in every header of the application. A file that uses the application's variables
   or functions includes this one, not the subsystem headers below by themselves: cl2000 chooses the
   order of a file's variables from the names the whole file declares, so a file that saw fewer
   declarations would get another order. After a change in any of them run tools/ebss_solve.py --all.
   The comment after a variable is its evidence in map/names.tsv; "telemetry page" and "A451 page"
   are the frames of comm/arm_link.c. var_XXXX has no name yet; XXXX is its address. */
#ifndef GLOBALS_H
#define GLOBALS_H
#include "F2806x_Device.h"
#include "F2806x_Adc.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_ECap.h"
#include "F2806x_EPwm.h"
#include "F2806x_GlobalPrototypes.h"
#include "F2806x_Gpio.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_Sci.h"
#include "F2806x_SysCtrl.h"
#include <string.h>
#include <math.h>
#include "os.h"
#include "sci.h"

#include "settings.h"
#include "faults.h"
#include "arm_link.h"
#include "bms_link.h"
#include "battery.h"
#include "converter.h"
#include "pv.h"
#include "grid.h"
#include "ups.h"
#include "meas.h"
#include "run_state.h"
#include "util.h"
#include "unused.h"
#include "ti_support.h"

#endif
