/* power_limits.h: the battery power limits */
#ifndef POWER_LIMITS_H
#define POWER_LIMITS_H

#include "F2806x_Device.h"
#include "util.h"

extern unsigned int var_D300;
extern unsigned int var_D301;
extern unsigned int var_D302;
extern unsigned int var_D303;
extern unsigned int var_D304;
extern unsigned int var_D305;
extern unsigned int var_D306;
extern union bits16_u var_D307;
extern unsigned int var_D308;
extern unsigned int var_D309;
extern unsigned int var_D30A;
extern unsigned int var_D30B;
extern unsigned int var_D30C;
extern unsigned int var_D30D;
extern unsigned int var_D30E;
extern unsigned int var_D30F;
extern unsigned int var_D310;
extern unsigned int var_D311;
extern unsigned int var_D312;
extern unsigned int var_D313;
extern unsigned int var_D314;
extern unsigned int var_D315;
extern unsigned int var_D316;
extern unsigned int var_D317;
extern unsigned int var_D318;
extern unsigned int var_D319;
extern unsigned int var_D31A;
extern float var_D31C;
extern float var_D31E;
extern float var_D320;
extern float var_D322;
extern float var_D324;
extern float var_D326;
extern float var_D328;
extern float var_D32A;
extern float var_D32C;
extern float var_D32E;
extern float var_D330;
extern float var_D332;
extern float var_D334;
extern float var_D336;

/* power_limits.c */
void task2_control(void);
void soft_start_permit(void);
float batt_power_blocks(float a1);
void soc_power_limits(void);
void current_limit_tapers(float a1);
void batt_power_setpoint(void);
void soc_floor(void);
void full_current_trim(void);
void batt_voltage_monitor(void);
void ctl_voltage_limits_set(void);
void hv_current_max_set(void);
void status_led_and_reset(void);

#endif
