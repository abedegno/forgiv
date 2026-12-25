/* state.h: the application start-up and the operating states. */
#ifndef STATE_H
#define STATE_H

void app_init(void);
void inv_off(void);
void relay_test_abort(void);
void app_vars_init(void);
void settings_defaults(void);
void init_defaults(void);
void rcmu_init(void);

#endif
