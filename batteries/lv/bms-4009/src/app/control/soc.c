/* SOC from open-circuit voltage, averaged lookups and current-rate levels.
   4009: a new six-column lookup feeds the first average and a charge-rate classifier; the
   3022 lookup (with a sixth curve) feeds two more averages, the 3022 classifier and a
   discharge-rate classifier; a hold check counts low-current time at low cell levels. */
/* at: soc_lookup_voltage 0x0802D720, soc_update_voltage_average 0x0802E35A, soc_classify_charge_rate 0x0802E3D8, soc_lookup_voltage_wide 0x0802E6F0, soc_update_wide_average_low 0x0802F6EE, soc_classify_current_rate 0x0802F76E, soc_update_wide_average_high 0x0802FA44, soc_classify_discharge_rate 0x0802FAC6, soc_check_low_rate_hold 0x0802FDCC */
/* at: soc_voltage_curve_0_1 0x08039C18, soc_voltage_curve_2 0x08039CBA, soc_voltage_curve_3 0x08039D5C, soc_voltage_curve_4 0x08039DFE, soc_voltage_curve_5 0x08039EA0, soc_rest_curve_0_1 0x08039F42, soc_rest_curve_2 0x08039FA4, soc_rest_curve_3 0x0803A006, soc_rest_curve_4 0x0803A068, soc_rest_curve_5 0x0803A0CA */
/* at: soc_avg_index 0x200006B8, soc_wide_low_index 0x200006B9, soc_wide_high_index 0x200006BA, soc_hold_ticks 0x200006BC, soc_avg_buf 0x20004BB6, soc_charge_count 0x20004BC0, soc_wide_low_buf 0x20004BCC, soc_rate_count 0x20004BD6, soc_wide_high_buf 0x20004BE2, soc_discharge_count 0x20004BEC, measurement_rated_capacity 0x200001B2, measurement_current_mode 0x200000A9, measurement_current 0x2000015C, __aeabi_f2iz 0x08039048 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I follow voltage/temperature lookups, trimmed averaging and current-rate classification here.
   name: Curve variants follow the selector values; I do not infer cell chemistry.
   match: I retain the short interpolation scopes and the unread address comparisons. */
#include <stdlib.h>
#include "../../include/ghidra_types.h"

const ushort soc_voltage_curve_0_1[9][9] = {
    {0, 2500, 2500, 2500, 2500, 2500, 2500, 2500, 2500},
    {5, 3125, 3127, 3131, 3113, 3064, 2978, 2852, 2681},
    {10, 3173, 3171, 3174, 3155, 3128, 3082, 2999, 2813},
    {15, 3194, 3193, 3196, 3180, 3160, 3131, 3075, 2918},
    {20, 3220, 3219, 3223, 3207, 3189, 3166, 3126, 2999},
    {25, 3236, 3236, 3240, 3224, 3208, 3188, 3157, 3059},
    {30, 3256, 3253, 3255, 3238, 3221, 3203, 3177, 3101},
    {35, 3265, 3261, 3262, 3246, 3230, 3213, 3190, 3131},
    {40, 3268, 3264, 3266, 3250, 3235, 3220, 3200, 3153},
};
const ushort soc_voltage_curve_2[9][9] = {
    {0, 2500, 2500, 2500, 2500, 2500, 2500, 2500, 2500},
    {5, 3123, 3123, 3111, 3092, 3012, 2867, 2721, 2625},
    {10, 3167, 3164, 3153, 3142, 3103, 3018, 2853, 2724},
    {15, 3189, 3187, 3180, 3169, 3143, 3091, 2954, 2812},
    {20, 3215, 3213, 3207, 3196, 3174, 3133, 3031, 2890},
    {25, 3231, 3230, 3225, 3215, 3194, 3159, 3082, 2955},
    {30, 3250, 3245, 3239, 3228, 3207, 3176, 3116, 3007},
    {35, 3258, 3253, 3247, 3235, 3216, 3187, 3139, 3047},
    {40, 3262, 3257, 3252, 3240, 3222, 3195, 3156, 3077},
};
const ushort soc_voltage_curve_3[9][9] = {
    {0, 2500, 2500, 2500, 2500, 2500, 2500, 2500, 2500},
    {5, 3110, 3109, 3072, 3072, 2921, 2832, 2686, 2625},
    {10, 3153, 3152, 3130, 3126, 3048, 2982, 2806, 2722},
    {15, 3176, 3175, 3161, 3154, 3107, 3065, 2903, 2806},
    {20, 3201, 3200, 3188, 3179, 3142, 3112, 2980, 2880},
    {25, 3218, 3217, 3205, 3197, 3165, 3141, 3037, 2942},
    {30, 3235, 3231, 3217, 3210, 3179, 3160, 3076, 2991},
    {35, 3243, 3239, 3226, 3218, 3190, 3173, 3104, 3028},
    {40, 3248, 3245, 3232, 3224, 3198, 3183, 3124, 3057},
};
const ushort soc_voltage_curve_4[9][9] = {
    {0, 2500, 2500, 2500, 2500, 2500, 2500, 2500, 2500},
    {5, 3088, 3089, 2999, 2957, 2867, 2788, 2672, 2682},
    {10, 3135, 3134, 3097, 3059, 3006, 2935, 2782, 2881},
    {15, 3156, 3157, 3138, 3130, 3074, 3025, 2872, 2958},
    {20, 3182, 3182, 3166, 3161, 3114, 3079, 2945, 3004},
    {25, 3199, 3199, 3183, 3179, 3139, 3111, 3001, 3035},
    {30, 3214, 3213, 3195, 3191, 3155, 3133, 3042, 3057},
    {35, 3223, 3221, 3205, 3200, 3166, 3148, 3071, 3073},
    {40, 3229, 3228, 3212, 3207, 3175, 3159, 3092, 3085},
};
const ushort soc_voltage_curve_5[9][9] = {
    {0, 2500, 2500, 2500, 2500, 2500, 2500, 2500, 2500},
    {5, 3083, 3076, 2999, 3035, 2835, 2788, 2671, 2661},
    {10, 3132, 3126, 3097, 3096, 2977, 2935, 2781, 2756},
    {15, 3153, 3147, 3127, 3121, 3051, 3025, 2869, 2832},
    {20, 3179, 3173, 3153, 3148, 3094, 3074, 2935, 2894},
    {25, 3196, 3191, 3170, 3165, 3121, 3105, 2985, 2945},
    {30, 3211, 3204, 3182, 3179, 3138, 3125, 3020, 2984},
    {35, 3220, 3212, 3191, 3188, 3151, 3140, 3045, 3013},
    {40, 3226, 3219, 3197, 3195, 3160, 3151, 3065, 3035},
};
const ushort soc_rest_curve_0_1[7][7] = {
    {70, 3370, 3372, 3374, 3386, 3393, 3402},
    {75, 3371, 3374, 3375, 3387, 3397, 3408},
    {80, 3372, 3375, 3376, 3398, 3402, 3414},
    {85, 3384, 3387, 3388, 3412, 3418, 3424},
    {90, 3386, 3389, 3392, 3419, 3429, 3439},
    {95, 3389, 3396, 3402, 3438, 3444, 3472},
    {100, 3650, 3650, 3650, 3650, 3650, 3650},
};
const ushort soc_rest_curve_2[7][7] = {
    {70, 3377, 3378, 3383, 3394, 3402, 3426},
    {75, 3378, 3380, 3386, 3397, 3408, 3434},
    {80, 3380, 3382, 3388, 3411, 3414, 3444},
    {85, 3392, 3395, 3402, 3426, 3433, 3458},
    {90, 3395, 3399, 3409, 3445, 3447, 3482},
    {95, 3400, 3405, 3417, 3459, 3471, 3537},
    {100, 3650, 3650, 3650, 3650, 3650, 3650},
};
const ushort soc_rest_curve_3[7][7] = {
    {70, 3388, 3390, 3401, 3403, 3419, 3434},
    {75, 3390, 3392, 3404, 3407, 3426, 3442},
    {80, 3393, 3394, 3408, 3432, 3434, 3453},
    {85, 3399, 3408, 3423, 3465, 3485, 3488},
    {90, 3405, 3413, 3432, 3476, 3495, 3503},
    {95, 3408, 3414, 3444, 3489, 3512, 3552},
    {100, 3650, 3650, 3650, 3650, 3650, 3650},
};
const ushort soc_rest_curve_4[7][7] = {
    {70, 3406, 3406, 3421, 3420, 3441, 3455},
    {75, 3409, 3408, 3426, 3424, 3448, 3464},
    {80, 3412, 3411, 3444, 3480, 3487, 3496},
    {85, 3426, 3426, 3455, 3482, 3497, 3502},
    {90, 3430, 3429, 3475, 3498, 3500, 3521},
    {95, 3431, 3436, 3524, 3535, 3543, 3590},
    {100, 3650, 3650, 3650, 3650, 3650, 3650},
};
const ushort soc_rest_curve_5[7][7] = {
    {70, 3413, 3417, 3431, 3429, 3450, 3449},
    {75, 3416, 3421, 3436, 3445, 3458, 3458},
    {80, 3420, 3424, 3445, 3462, 3489, 3499},
    {85, 3428, 3429, 3458, 3481, 3501, 3503},
    {90, 3431, 3436, 3475, 3506, 3502, 3526},
    {95, 3441, 3452, 3534, 3540, 3554, 3599},
    {100, 3650, 3650, 3650, 3650, 3650, 3650},
};

extern ushort measurement_rated_capacity;
extern uchar measurement_current_mode;
extern float measurement_current;
int __aeabi_f2iz(float);
uchar soc_avg_index = 0;
uchar soc_wide_low_index = 0;
uchar soc_wide_high_index = 0;
ushort soc_hold_ticks[4] = {0, 0, 0, 0};
uchar soc_avg_buf[10];
ushort soc_charge_count[6];
uchar soc_wide_low_buf[10];
ushort soc_rate_count[6];
uchar soc_wide_high_buf[10];
ushort soc_discharge_count[6];

/* 4009: a second open-circuit lookup over six temperature columns and seven rows, returning
   1 to 100.
   match: each block's offset is its own function-scope local. The code and graph are the same
   as one block-scoped offset, but the declaration order renumbers the allocator's nodes; this
   order (found with armreplay, checked by compiling) leaves blocks 26 and 33 with each other's
   registers (21 raw). */
uchar soc_lookup_voltage(ushort cell_voltage, ushort temperature, uchar curve_variant) {
    short soc_offset_9;
    short soc_offset_15;
    short soc_offset_19;
    short soc_offset_22;
    short soc_offset_29;
    short soc_offset_32;
    uchar row;
    uchar found_columns = 0;
    short column_soc[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    if (curve_variant == 0) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][1] - soc_rest_curve_0_1[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][2] - soc_rest_curve_0_1[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][3] - soc_rest_curve_0_1[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][4] - soc_rest_curve_0_1[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][5] - soc_rest_curve_0_1[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][6] - soc_rest_curve_0_1[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 1) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][1] - soc_rest_curve_0_1[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][2] - soc_rest_curve_0_1[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][3] - soc_rest_curve_0_1[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][4])) {
                found_columns |= 0x08;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][4] - soc_rest_curve_0_1[row - 1][4]) * 1000 / 5;
                    soc_offset_9 = (cell_voltage - soc_rest_curve_0_1[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_0_1[row - 1][0] + soc_offset_9;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][5] - soc_rest_curve_0_1[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_0_1[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_0_1[row][6] - soc_rest_curve_0_1[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_0_1[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_0_1[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 2) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_2[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][1] - soc_rest_curve_2[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_2[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_2[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][2] - soc_rest_curve_2[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_2[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_2[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][3] - soc_rest_curve_2[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_2[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_2[row][4])) {
                found_columns |= 0x08;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][4] - soc_rest_curve_2[row - 1][4]) * 1000 / 5;
                    soc_offset_15 = (cell_voltage - soc_rest_curve_2[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_2[row - 1][0] + soc_offset_15;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_2[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][5] - soc_rest_curve_2[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_2[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_2[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_2[row][6] - soc_rest_curve_2[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_2[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_2[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 3) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_3[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][1] - soc_rest_curve_3[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_3[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_3[row][2])) {
                found_columns |= 0x02;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][2] - soc_rest_curve_3[row - 1][2]) * 1000 / 5;
                    soc_offset_19 = (cell_voltage - soc_rest_curve_3[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_3[row - 1][0] + soc_offset_19;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_3[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][3] - soc_rest_curve_3[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_3[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_3[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][4] - soc_rest_curve_3[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_3[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_3[row][5])) {
                found_columns |= 0x10;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][5] - soc_rest_curve_3[row - 1][5]) * 1000 / 5;
                    soc_offset_22 = (cell_voltage - soc_rest_curve_3[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_3[row - 1][0] + soc_offset_22;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_3[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_3[row][6] - soc_rest_curve_3[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_3[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_3[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 4) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_4[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][1] - soc_rest_curve_4[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_4[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_4[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][2] - soc_rest_curve_4[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_4[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_4[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][3] - soc_rest_curve_4[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_4[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_4[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][4] - soc_rest_curve_4[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_4[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_4[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][5] - soc_rest_curve_4[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_4[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_4[row][6])) {
                found_columns |= 0x20;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_4[row][6] - soc_rest_curve_4[row - 1][6]) * 1000 / 5;
                    soc_offset_29 = (cell_voltage - soc_rest_curve_4[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_4[row - 1][0] + soc_offset_29;
                }
            }
        }
    } else if (curve_variant == 5) {
        for (row = 1; row < 7; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_rest_curve_5[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][1] - soc_rest_curve_5[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_5[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_rest_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_rest_curve_5[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][2] - soc_rest_curve_5[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_5[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_rest_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_rest_curve_5[row][3])) {
                found_columns |= 0x04;
                {
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][3] - soc_rest_curve_5[row - 1][3]) * 1000 / 5;
                    soc_offset_32 = (cell_voltage - soc_rest_curve_5[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_rest_curve_5[row - 1][0] + soc_offset_32;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_rest_curve_5[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][4] - soc_rest_curve_5[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_5[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_rest_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_rest_curve_5[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][5] - soc_rest_curve_5[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_5[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_rest_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_rest_curve_5[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_rest_curve_5[row][6] - soc_rest_curve_5[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_rest_curve_5[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_rest_curve_5[row - 1][0] + soc_offset;
                }
            }
        }
    }
    if (temperature >= 3180)
        column_soc[0] = column_soc[1];
    else if (temperature >= 3080)
        column_soc[0] =
            column_soc[1] + (3180 - temperature) * (short)(column_soc[2] - column_soc[1]) / 100;
    else if (temperature >= 2980)
        column_soc[0] =
            column_soc[2] + (3080 - temperature) * (short)(column_soc[3] - column_soc[2]) / 100;
    else if (temperature >= 2930)
        column_soc[0] =
            column_soc[3] + (2980 - temperature) * (short)(column_soc[4] - column_soc[3]) / 50;
    else if (temperature >= 2830)
        column_soc[0] =
            column_soc[4] + (2930 - temperature) * (short)(column_soc[5] - column_soc[4]) / 100;
    else if (temperature >= 2780)
        column_soc[0] =
            column_soc[5] + (2830 - temperature) * (short)(column_soc[6] - column_soc[5]) / 50;
    else if (temperature >= 2730)
        column_soc[0] =
            column_soc[6] + (2780 - temperature) * (short)(column_soc[6] - column_soc[5]) / 50;
    else
        column_soc[0] = column_soc[6];
    if (column_soc[0] < 1)
        column_soc[0] = 1;
    else if (column_soc[0] > 100)
        column_soc[0] = 100;
    return (uchar)column_soc[0];
}

/* Averages the last ten voltage lookups after dropping the highest and lowest. Returns 0 until
   all ten are nonzero. curve_variant 0xFF clears the samples. */
uchar soc_update_voltage_average(ushort cell_voltage, ushort temperature, uchar curve_variant) {
    ushort sample_sum = 0;
    uchar sample_index = 0;
    uchar maximum_sample, minimum_sample;
    if (curve_variant == 0xff) {
        if (soc_avg_buf[0] != 0) {
            for (sample_index = 0; sample_index < 10; sample_index++)
                soc_avg_buf[sample_index] = 0;
        }
        return 0;
    }
    if (soc_avg_index < 10) {
        soc_avg_buf[soc_avg_index] = soc_lookup_voltage(cell_voltage, temperature, curve_variant);
        soc_avg_index++;
    } else {
        soc_avg_index = 0;
        soc_avg_buf[soc_avg_index] = soc_lookup_voltage(cell_voltage, temperature, curve_variant);
        soc_avg_index++;
    }
    maximum_sample = soc_avg_buf[0];
    minimum_sample = soc_avg_buf[0];
    for (sample_index = 0; sample_index < 10; sample_index++) {
        if (soc_avg_buf[sample_index] == 0)
            return 0;
        if (soc_avg_buf[sample_index] > maximum_sample)
            maximum_sample = soc_avg_buf[sample_index];
        if (soc_avg_buf[sample_index] < minimum_sample)
            minimum_sample = soc_avg_buf[sample_index];
        sample_sum += soc_avg_buf[sample_index];
    }
    sample_sum = sample_sum - maximum_sample - minimum_sample;
    sample_sum = sample_sum >> 3;
    if (sample_sum > 100)
        sample_sum = 100;
    return sample_sum;
}

/* Returns a class from 0 to 4 for a charge current that has held steady, or 0xFF for none. The
   bands end at 0.5, 1.5, 2.8, 4.3 and 5.5 times rated capacity, in the units of the current
   argument. */
uchar soc_classify_charge_rate(ushort unused, int current) {
    int current_sample = current;
    uchar rate_class = 0xff;
    uint capacity_reference = measurement_rated_capacity;
    if (measurement_current_mode == 1) {
        if (abs(current_sample) < capacity_reference * 5 / 10) {
            if (soc_charge_count[0] <= 300)
                soc_charge_count[0]++;
            if (soc_charge_count[1] <= 300)
                soc_charge_count[1]++;
            if (soc_charge_count[2] <= 300)
                soc_charge_count[2]++;
            if (soc_charge_count[3] <= 300)
                soc_charge_count[3]++;
            if (soc_charge_count[4] <= 300)
                soc_charge_count[4]++;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 15 / 10) {
            if (soc_charge_count[0] > 5)
                soc_charge_count[0] -= 5;
            if (soc_charge_count[1] <= 300)
                soc_charge_count[1]++;
            if (soc_charge_count[2] <= 300)
                soc_charge_count[2]++;
            if (soc_charge_count[3] <= 300)
                soc_charge_count[3]++;
            if (soc_charge_count[4] <= 300)
                soc_charge_count[4]++;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 28 / 10) {
            if (soc_charge_count[0] > 5)
                soc_charge_count[0] -= 5;
            if (soc_charge_count[1] > 5)
                soc_charge_count[1] -= 5;
            if (soc_charge_count[2] <= 300)
                soc_charge_count[2]++;
            if (soc_charge_count[3] <= 300)
                soc_charge_count[3]++;
            if (soc_charge_count[4] <= 300)
                soc_charge_count[4]++;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 43 / 10) {
            if (soc_charge_count[0] > 5)
                soc_charge_count[0] -= 5;
            if (soc_charge_count[1] > 5)
                soc_charge_count[1] -= 5;
            if (soc_charge_count[2] > 5)
                soc_charge_count[2] -= 5;
            if (soc_charge_count[3] <= 300)
                soc_charge_count[3]++;
            if (soc_charge_count[4] <= 300)
                soc_charge_count[4]++;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 55 / 10) {
            if (soc_charge_count[0] > 5)
                soc_charge_count[0] -= 5;
            if (soc_charge_count[1] > 5)
                soc_charge_count[1] -= 5;
            if (soc_charge_count[2] > 5)
                soc_charge_count[2] -= 5;
            if (soc_charge_count[3] > 5)
                soc_charge_count[3] -= 5;
            if (soc_charge_count[4] <= 300)
                soc_charge_count[4]++;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 65 / 10) {
            if (soc_charge_count[0] > 5)
                soc_charge_count[0] -= 5;
            if (soc_charge_count[1] > 5)
                soc_charge_count[1] -= 5;
            if (soc_charge_count[2] > 5)
                soc_charge_count[2] -= 5;
            if (soc_charge_count[3] > 5)
                soc_charge_count[3] -= 5;
            if (soc_charge_count[4] > 5)
                soc_charge_count[4] -= 5;
            if (soc_charge_count[5] <= 300)
                soc_charge_count[5]++;
        } else {
            soc_charge_count[0] = 0;
            soc_charge_count[1] = 0;
            soc_charge_count[2] = 0;
            soc_charge_count[3] = 0;
            soc_charge_count[4] = 0;
            soc_charge_count[5] = 0;
        }
        if (soc_charge_count[0] >= 300)
            rate_class = 0;
        else if (soc_charge_count[1] >= 300)
            rate_class = 1;
        else if (soc_charge_count[2] >= 300)
            rate_class = 2;
        else if (soc_charge_count[3] >= 300)
            rate_class = 3;
        else if (soc_charge_count[4] >= 300)
            rate_class = 4;
        else if (soc_charge_count[5] >= 300)
            return 0xff;
    } else {
        rate_class = 0xff;
        soc_charge_count[0] = 0;
        soc_charge_count[1] = 0;
        soc_charge_count[2] = 0;
        soc_charge_count[3] = 0;
        soc_charge_count[4] = 0;
        soc_charge_count[5] = 0;
    }
    return rate_class;
}

/* The lookup is the same column block 40 times, with a few spellings varied. The four
   unread pointer comparisons into diag emit no code: armcc deletes them after register
   allocation, but until then each keeps a table address live and so decides which of
   r3, r7 and ip the block's upper value, row index and previous entry take (case 3
   column 7, case 4 columns 3, 5 and 7). See evidence/matching/soc-context-review.md. */
/* Interpolates a selected voltage curve across temperature columns.
   match: The short interpolation temporaries and four address diagnostics affect allocation.
   I preserve their scopes, casts and expression grouping. */
uchar soc_lookup_voltage_wide(ushort cell_voltage, ushort temperature, uchar curve_variant) {
    short soc_offset_3;
    short soc_offset_37;
    short soc_offset_41;
    uchar row;
    uchar found_columns = 0;
    short column_soc[9] = {0, 40, 40, 40, 40, 40, 40, 40, 40};
    if (curve_variant == 0) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][1] - soc_voltage_curve_0_1[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][2] - soc_voltage_curve_0_1[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][3] - soc_voltage_curve_0_1[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][4])) {
                found_columns |= 0x08;
                {
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][4] - soc_voltage_curve_0_1[row - 1][4]) * 1000 / 5;
                    soc_offset_3 = (cell_voltage - soc_voltage_curve_0_1[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_0_1[row - 1][0] + soc_offset_3;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][5] - soc_voltage_curve_0_1[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][6] - soc_voltage_curve_0_1[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][7] - soc_voltage_curve_0_1[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][8] - soc_voltage_curve_0_1[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 1) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][1] - soc_voltage_curve_0_1[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][2] - soc_voltage_curve_0_1[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][3] - soc_voltage_curve_0_1[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][4] - soc_voltage_curve_0_1[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][5] - soc_voltage_curve_0_1[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][6] - soc_voltage_curve_0_1[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][7] - soc_voltage_curve_0_1[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_0_1[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_0_1[row][8] - soc_voltage_curve_0_1[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_0_1[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_0_1[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 2) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_2[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][1] - soc_voltage_curve_2[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_2[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][2] - soc_voltage_curve_2[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_2[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][3] - soc_voltage_curve_2[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_2[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][4] - soc_voltage_curve_2[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_2[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][5] - soc_voltage_curve_2[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_2[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][6] - soc_voltage_curve_2[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_2[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][7] - soc_voltage_curve_2[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_2[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_2[row][8] - soc_voltage_curve_2[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_2[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_2[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 3) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_3[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][1] - soc_voltage_curve_3[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_3[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][2] - soc_voltage_curve_3[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_3[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][3] - soc_voltage_curve_3[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_3[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][4] - soc_voltage_curve_3[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_3[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][5] - soc_voltage_curve_3[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_3[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][6] - soc_voltage_curve_3[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_3[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][7] - soc_voltage_curve_3[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_3[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_3[row][8] - soc_voltage_curve_3[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_3[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_3[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 4) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_4[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][1] - soc_voltage_curve_4[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_4[row][2])) {
                found_columns |= 0x02;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][2] - soc_voltage_curve_4[row - 1][2]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_4[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][3] - soc_voltage_curve_4[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_4[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][4] - soc_voltage_curve_4[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_4[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][5] - soc_voltage_curve_4[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_4[row][6])) {
                found_columns |= 0x20;
                {
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][6] - soc_voltage_curve_4[row - 1][6]) * 1000 / 5;
                    soc_offset_37 = (cell_voltage - soc_voltage_curve_4[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_4[row - 1][0] + soc_offset_37;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_4[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][7] - soc_voltage_curve_4[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_4[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_4[row][8] - soc_voltage_curve_4[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_4[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_4[row - 1][0] + soc_offset;
                }
            }
        }
    } else if (curve_variant == 5) {
        for (row = 1; row < 9; row++) {
            if (((found_columns & 0x01) == 0) && (cell_voltage <= soc_voltage_curve_5[row][1])) {
                found_columns |= 0x01;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][1] - soc_voltage_curve_5[row - 1][1]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][1]) * 1000 / voltage_slope;
                    column_soc[1] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x02) == 0) && (cell_voltage <= soc_voltage_curve_5[row][2])) {
                found_columns |= 0x02;
                {
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][2] - soc_voltage_curve_5[row - 1][2]) * 1000 / 5;
                    soc_offset_41 = (cell_voltage - soc_voltage_curve_5[row - 1][2]) * 1000 / voltage_slope;
                    column_soc[2] = soc_voltage_curve_5[row - 1][0] + soc_offset_41;
                }
            }
            if (((found_columns & 0x04) == 0) && (cell_voltage <= soc_voltage_curve_5[row][3])) {
                found_columns |= 0x04;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][3] - soc_voltage_curve_5[row - 1][3]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][3]) * 1000 / voltage_slope;
                    column_soc[3] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x08) == 0) && (cell_voltage <= soc_voltage_curve_5[row][4])) {
                found_columns |= 0x08;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][4] - soc_voltage_curve_5[row - 1][4]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][4]) * 1000 / voltage_slope;
                    column_soc[4] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x10) == 0) && (cell_voltage <= soc_voltage_curve_5[row][5])) {
                found_columns |= 0x10;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][5] - soc_voltage_curve_5[row - 1][5]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][5]) * 1000 / voltage_slope;
                    column_soc[5] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x20) == 0) && (cell_voltage <= soc_voltage_curve_5[row][6])) {
                found_columns |= 0x20;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][6] - soc_voltage_curve_5[row - 1][6]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][6]) * 1000 / voltage_slope;
                    column_soc[6] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x40) == 0) && (cell_voltage <= soc_voltage_curve_5[row][7])) {
                found_columns |= 0x40;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][7] - soc_voltage_curve_5[row - 1][7]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][7]) * 1000 / voltage_slope;
                    column_soc[7] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
            if (((found_columns & 0x80) == 0) && (cell_voltage <= soc_voltage_curve_5[row][8])) {
                found_columns |= 0x80;
                {
                    short soc_offset;
                    int voltage_slope;
                    voltage_slope = (soc_voltage_curve_5[row][8] - soc_voltage_curve_5[row - 1][8]) * 1000 / 5;
                    soc_offset = (cell_voltage - soc_voltage_curve_5[row - 1][8]) * 1000 / voltage_slope;
                    column_soc[8] = soc_voltage_curve_5[row - 1][0] + soc_offset;
                }
            }
        }
    }
    if (temperature >= 3180)
        column_soc[0] = column_soc[1];
    else if (temperature >= 3080)
        column_soc[0] =
            column_soc[1] + (3180 - temperature) * (short)(column_soc[2] - column_soc[1]) / 100;
    else if (temperature >= 2980)
        column_soc[0] =
            column_soc[2] + (3080 - temperature) * (short)(column_soc[3] - column_soc[2]) / 100;
    else if (temperature >= 2930)
        column_soc[0] =
            column_soc[3] + (2980 - temperature) * (short)(column_soc[4] - column_soc[3]) / 50;
    else if (temperature >= 2830)
        column_soc[0] =
            column_soc[4] + (2930 - temperature) * (short)(column_soc[5] - column_soc[4]) / 100;
    else if (temperature >= 2780)
        column_soc[0] =
            column_soc[5] + (2830 - temperature) * (short)(column_soc[6] - column_soc[5]) / 50;
    else if (temperature >= 2730)
        column_soc[0] =
            column_soc[6] + (2780 - temperature) * (short)(column_soc[7] - column_soc[6]) / 50;
    else if (temperature >= 2630)
        column_soc[0] =
            column_soc[7] + (2730 - temperature) * (short)(column_soc[8] - column_soc[7]) / 100;
    else
        column_soc[0] = column_soc[8];
    if (column_soc[0] < 1)
        column_soc[0] = 1;
    else if (column_soc[0] > 40)
        column_soc[0] = 40;
    return (uchar)column_soc[0];
}

/* The same average as soc_update_voltage_average, taken from the wide curve. Returns 0 until
   all ten samples are nonzero. */
uchar soc_update_wide_average_low(ushort cell_voltage, ushort temperature, uchar curve_variant) {
    ushort sample_sum = 0;
    uchar sample_index = 0;
    uchar maximum_sample, minimum_sample;
    if (curve_variant == 0xff) {
        if (soc_wide_low_buf[0] != 0) {
            for (sample_index = 0; sample_index < 10; sample_index++)
                soc_wide_low_buf[sample_index] = 0;
        }
        return 0;
    }
    if (soc_wide_low_index < 10) {
        soc_wide_low_buf[soc_wide_low_index] = soc_lookup_voltage_wide(cell_voltage, temperature, curve_variant);
        soc_wide_low_index++;
    } else {
        soc_wide_low_index = 0;
        soc_wide_low_buf[soc_wide_low_index] = soc_lookup_voltage_wide(cell_voltage, temperature, curve_variant);
        soc_wide_low_index++;
    }
    maximum_sample = soc_wide_low_buf[0];
    minimum_sample = soc_wide_low_buf[0];
    for (sample_index = 0; sample_index < 10; sample_index++) {
        if (soc_wide_low_buf[sample_index] == 0)
            return 0;
        if (soc_wide_low_buf[sample_index] > maximum_sample)
            maximum_sample = soc_wide_low_buf[sample_index];
        if (soc_wide_low_buf[sample_index] < minimum_sample)
            minimum_sample = soc_wide_low_buf[sample_index];
        sample_sum += soc_wide_low_buf[sample_index];
    }
    sample_sum = sample_sum - maximum_sample - minimum_sample;
    sample_sum = sample_sum >> 3;
    if (sample_sum > 100)
        sample_sum = 100;
    return sample_sum;
}

/* Returns a class from 1 to 5 for a discharge current that has been at least that high for long
   enough, or 0xFF for none. The highest class that qualifies wins. */
uchar soc_classify_current_rate(ushort unused, int current) {
    int current_sample = current;
    uchar rate_class = 0xff;
    uint capacity_reference = measurement_rated_capacity;
    uchar rate_index;
    if (measurement_current_mode == 2) {
        if (abs(current_sample) < capacity_reference * 5 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            for (rate_index = 1; rate_index < 6; rate_index++) {
                if (soc_rate_count[rate_index] > 5)
                    soc_rate_count[rate_index] -= 5;
                else
                    soc_rate_count[rate_index] = 0;
            }
        } else if (abs(current_sample) < capacity_reference * 15 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            if (soc_rate_count[1] <= 300)
                soc_rate_count[1]++;
            for (rate_index = 2; rate_index < 6; rate_index++) {
                if (soc_rate_count[rate_index] > 5)
                    soc_rate_count[rate_index] -= 5;
                else
                    soc_rate_count[rate_index] = 0;
            }
        } else if (abs(current_sample) < capacity_reference * 28 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            if (soc_rate_count[1] <= 300)
                soc_rate_count[1]++;
            if (soc_rate_count[2] <= 300)
                soc_rate_count[2]++;
            for (rate_index = 3; rate_index < 6; rate_index++) {
                if (soc_rate_count[rate_index] > 5)
                    soc_rate_count[rate_index] -= 5;
                else
                    soc_rate_count[rate_index] = 0;
            }
        } else if (abs(current_sample) < capacity_reference * 43 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            if (soc_rate_count[1] <= 300)
                soc_rate_count[1]++;
            if (soc_rate_count[2] <= 300)
                soc_rate_count[2]++;
            if (soc_rate_count[3] <= 300)
                soc_rate_count[3]++;
            for (rate_index = 4; rate_index < 6; rate_index++) {
                if (soc_rate_count[rate_index] > 5)
                    soc_rate_count[rate_index] -= 5;
                else
                    soc_rate_count[rate_index] = 0;
            }
        } else if (abs(current_sample) < capacity_reference * 55 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            if (soc_rate_count[1] <= 300)
                soc_rate_count[1]++;
            if (soc_rate_count[2] <= 300)
                soc_rate_count[2]++;
            if (soc_rate_count[3] <= 300)
                soc_rate_count[3]++;
            if (soc_rate_count[4] <= 300)
                soc_rate_count[4]++;
            for (rate_index = 5; rate_index < 6; rate_index++) {
                if (soc_rate_count[rate_index] > 5)
                    soc_rate_count[rate_index] -= 5;
                else
                    soc_rate_count[rate_index] = 0;
            }
        } else if (abs(current_sample) < capacity_reference * 65 / 10) {
            if (soc_rate_count[0] <= 300)
                soc_rate_count[0]++;
            if (soc_rate_count[1] <= 300)
                soc_rate_count[1]++;
            if (soc_rate_count[2] <= 300)
                soc_rate_count[2]++;
            if (soc_rate_count[3] <= 300)
                soc_rate_count[3]++;
            if (soc_rate_count[4] <= 300)
                soc_rate_count[4]++;
            if (soc_rate_count[5] <= 300)
                soc_rate_count[5]++;
        } else {
            soc_rate_count[0] = 0;
            soc_rate_count[1] = 0;
            soc_rate_count[2] = 0;
            soc_rate_count[3] = 0;
            soc_rate_count[4] = 0;
            soc_rate_count[5] = 0;
        }
        if (soc_rate_count[5] >= 300)
            rate_class = 5;
        else if (soc_rate_count[4] >= 300)
            rate_class = 4;
        else if (soc_rate_count[3] >= 300)
            rate_class = 3;
        else if (soc_rate_count[2] >= 300)
            rate_class = 2;
        else if (soc_rate_count[1] >= 300)
            rate_class = 1;
        else if (soc_rate_count[0] >= 300)
            rate_class = 0xff;
        else
            rate_class = 0xff;
    } else {
        soc_rate_count[0] = 0;
        soc_rate_count[1] = 0;
        soc_rate_count[2] = 0;
        soc_rate_count[3] = 0;
        soc_rate_count[4] = 0;
        soc_rate_count[5] = 0;
    }
    return rate_class;
}

/* The same average again with its own samples. It returns 100 when curve_variant is 0xFF. */
uchar soc_update_wide_average_high(ushort cell_voltage, ushort temperature, uchar curve_variant) {
    ushort sample_sum = 0;
    uchar sample_index = 0;
    uchar maximum_sample, minimum_sample;
    if (curve_variant == 0xff) {
        if (soc_wide_high_buf[0] != 0) {
            for (sample_index = 0; sample_index < 10; sample_index++)
                soc_wide_high_buf[sample_index] = 0;
        }
        return 100;
    }
    if (soc_wide_high_index < 10) {
        soc_wide_high_buf[soc_wide_high_index] = soc_lookup_voltage_wide(cell_voltage, temperature, curve_variant);
        soc_wide_high_index++;
    } else {
        soc_wide_high_index = 0;
        soc_wide_high_buf[soc_wide_high_index] = soc_lookup_voltage_wide(cell_voltage, temperature, curve_variant);
        soc_wide_high_index++;
    }
    maximum_sample = soc_wide_high_buf[0];
    minimum_sample = soc_wide_high_buf[0];
    for (sample_index = 0; sample_index < 10; sample_index++) {
        if (soc_wide_high_buf[sample_index] == 0)
            return 100;
        if (soc_wide_high_buf[sample_index] > maximum_sample)
            maximum_sample = soc_wide_high_buf[sample_index];
        if (soc_wide_high_buf[sample_index] < minimum_sample)
            minimum_sample = soc_wide_high_buf[sample_index];
        sample_sum += soc_wide_high_buf[sample_index];
    }
    sample_sum = sample_sum - maximum_sample - minimum_sample;
    sample_sum = sample_sum >> 3;
    if (sample_sum > 100)
        sample_sum = 100;
    return sample_sum;
}

/* The discharge version of soc_classify_charge_rate, with the same bands. */
uchar soc_classify_discharge_rate(ushort unused, int current) {
    int current_sample = current;
    uchar rate_class = 0xff;
    uint capacity_reference = measurement_rated_capacity;
    if (measurement_current_mode == 2) {
        if (abs(current_sample) < capacity_reference * 5 / 10) {
            if (soc_discharge_count[0] <= 300)
                soc_discharge_count[0]++;
            if (soc_discharge_count[1] <= 300)
                soc_discharge_count[1]++;
            if (soc_discharge_count[2] <= 300)
                soc_discharge_count[2]++;
            if (soc_discharge_count[3] <= 300)
                soc_discharge_count[3]++;
            if (soc_discharge_count[4] <= 300)
                soc_discharge_count[4]++;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 15 / 10) {
            if (soc_discharge_count[0] > 5)
                soc_discharge_count[0] -= 5;
            if (soc_discharge_count[1] <= 300)
                soc_discharge_count[1]++;
            if (soc_discharge_count[2] <= 300)
                soc_discharge_count[2]++;
            if (soc_discharge_count[3] <= 300)
                soc_discharge_count[3]++;
            if (soc_discharge_count[4] <= 300)
                soc_discharge_count[4]++;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 28 / 10) {
            if (soc_discharge_count[0] > 5)
                soc_discharge_count[0] -= 5;
            if (soc_discharge_count[1] > 5)
                soc_discharge_count[1] -= 5;
            if (soc_discharge_count[2] <= 300)
                soc_discharge_count[2]++;
            if (soc_discharge_count[3] <= 300)
                soc_discharge_count[3]++;
            if (soc_discharge_count[4] <= 300)
                soc_discharge_count[4]++;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 43 / 10) {
            if (soc_discharge_count[0] > 5)
                soc_discharge_count[0] -= 5;
            if (soc_discharge_count[1] > 5)
                soc_discharge_count[1] -= 5;
            if (soc_discharge_count[2] > 5)
                soc_discharge_count[2] -= 5;
            if (soc_discharge_count[3] <= 300)
                soc_discharge_count[3]++;
            if (soc_discharge_count[4] <= 300)
                soc_discharge_count[4]++;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 55 / 10) {
            if (soc_discharge_count[0] > 5)
                soc_discharge_count[0] -= 5;
            if (soc_discharge_count[1] > 5)
                soc_discharge_count[1] -= 5;
            if (soc_discharge_count[2] > 5)
                soc_discharge_count[2] -= 5;
            if (soc_discharge_count[3] > 5)
                soc_discharge_count[3] -= 5;
            if (soc_discharge_count[4] <= 300)
                soc_discharge_count[4]++;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else if (abs(current_sample) < capacity_reference * 65 / 10) {
            if (soc_discharge_count[0] > 5)
                soc_discharge_count[0] -= 5;
            if (soc_discharge_count[1] > 5)
                soc_discharge_count[1] -= 5;
            if (soc_discharge_count[2] > 5)
                soc_discharge_count[2] -= 5;
            if (soc_discharge_count[3] > 5)
                soc_discharge_count[3] -= 5;
            if (soc_discharge_count[4] > 5)
                soc_discharge_count[4] -= 5;
            if (soc_discharge_count[5] <= 300)
                soc_discharge_count[5]++;
        } else {
            soc_discharge_count[0] = 0;
            soc_discharge_count[1] = 0;
            soc_discharge_count[2] = 0;
            soc_discharge_count[3] = 0;
            soc_discharge_count[4] = 0;
            soc_discharge_count[5] = 0;
        }
        if (soc_discharge_count[5] >= 300)
            rate_class = 5;
        else if (soc_discharge_count[4] >= 300)
            rate_class = 4;
        else if (soc_discharge_count[3] >= 300)
            rate_class = 3;
        else if (soc_discharge_count[2] >= 300)
            rate_class = 2;
        else if (soc_discharge_count[1] >= 300)
            rate_class = 1;
        else if (soc_discharge_count[0] >= 300)
            return 0xff;
    } else {
        rate_class = 0xff;
        soc_discharge_count[0] = 0;
        soc_discharge_count[1] = 0;
        soc_discharge_count[2] = 0;
        soc_discharge_count[3] = 0;
        soc_discharge_count[4] = 0;
        soc_discharge_count[5] = 0;
    }
    return rate_class;
}

/* 4009: counts how long the current stays under 2.0, 3.3, 4.0 and 6.0 times the rate
   reference and reports a hold once a low cell voltage has lasted long enough. */
uchar soc_check_low_rate_hold(uint soc_estimate, uint capacity_step) {
    uchar low_soc_ready = 0;
    int current;
    if (measurement_current_mode == 2) {
        current = measurement_current;
        if (abs(current) < capacity_step * 20) {
            soc_hold_ticks[0]++;
            soc_hold_ticks[1]++;
            soc_hold_ticks[2]++;
            soc_hold_ticks[3]++;
        } else if (abs(current) < capacity_step * 33) {
            soc_hold_ticks[0] = 0;
            soc_hold_ticks[1]++;
            soc_hold_ticks[2]++;
            soc_hold_ticks[3]++;
        } else if (abs(current) < capacity_step * 40) {
            soc_hold_ticks[0] = 0;
            soc_hold_ticks[1] = 0;
            soc_hold_ticks[2]++;
            soc_hold_ticks[3]++;
        } else if (abs(current) < capacity_step * 60) {
            soc_hold_ticks[0] = 0;
            soc_hold_ticks[1] = 0;
            soc_hold_ticks[2] = 0;
            soc_hold_ticks[3]++;
        } else {
            soc_hold_ticks[0] = 0;
            soc_hold_ticks[1] = 0;
            soc_hold_ticks[2] = 0;
            soc_hold_ticks[3] = 0;
        }
        if (soc_estimate < 20 && soc_hold_ticks[2] >= 300) {
            low_soc_ready = 1;
            soc_hold_ticks[2] = 200;
        } else if (soc_estimate < 25 && soc_hold_ticks[1] >= 300) {
            low_soc_ready = 1;
            soc_hold_ticks[1] = 200;
        } else if (soc_estimate < 30 && soc_hold_ticks[0] >= 300) {
            low_soc_ready = 1;
            soc_hold_ticks[0] = 200;
        }
    } else {
        soc_hold_ticks[0] = 0;
        soc_hold_ticks[1] = 0;
        soc_hold_ticks[2] = 0;
        soc_hold_ticks[3] = 0;
    }
    return low_soc_ready;
}
