// cflags: -Ooff
/* ups_detect.c: Finds a dip of the grid voltage within a fraction of a period, for ups_transfer
   (control/converter_isr.c). */
#include "globals.h"

// ebss-begin
int ups_v_q = 0;
int ups_v_avg = 0;
int ups_v_amp = 0;
int ups_v_last = 0;
unsigned int ups_active_cnt = 0;
unsigned long ups_warmup = 0;
unsigned long ups_settle = 0;
// ebss-end

/* A second copy of rms32, so that the interrupt code has its own. */
unsigned int ups_rms32(unsigned long sum, unsigned int count)
{
    unsigned long root;
    unsigned int i;
    if (sum == 0 || count == 0) {
        return 0;
    } else {
        sum = sum / count;
        if (sum <= 0x400000) {
            root = (sum >> 10) + 63;
        } else if (sum <= 0x8000000) {
            root = (sum >> 12) + 255;
        } else {
            root = (sum >> 14) + 1023;
        }
        i = 0;
        if (i < 5) {
            do {
                root = (sum / root + root) >> 1;
                i++;
            } while (i < 5);
        }
        return root;
    }
}

/* The amplitude of the grid voltage from each sample and the one before. ups_v_q is the part a
   quarter period away: (sum of both x 4032 - v x 3969) / 4096. The state is bad at an average of
   1000 or less, or 4000 or more, and good from 2500 to 3500 (0.1 V). Starts after 0x1C200 + 0x17700
   samples, 11 s at 50 Hz. */
void ups_v_detect(struct ups_t *p)
{
    long long acc;
    acc = 0;
    acc = (long)(ups_v_q + ups_v_last) * 4032 - (long)p->v * 3969;
    ups_v_q = acc >> 12;
    acc = (unsigned long)p->v * p->v + (unsigned long)ups_v_q * ups_v_q;
    ups_v_amp = ups_rms32(acc, 1);
    ups_v_avg = (ups_v_amp >> 3) + ((unsigned long)7 * ups_v_avg >> 3);
    ups_v_last = p->v;
    p->v_avg = ups_v_avg;
    if (ups_warmup < 0x1C200) {
        ups_warmup += 1;
    } else if (ups_settle < 0x17700) {
        ups_settle += 1;
    } else {
        if (ups_v_avg <= 1000 || ups_v_avg >= 4000) {
            p->state = UPS_V_BAD;
        } else if (ups_v_avg >= 2500 && ups_v_avg <= 3500) {
            p->state = UPS_V_GOOD;
        }
        if (p->active == 1) {
            if (ups_active_cnt++ >= 768) {
                p->active = 0;
                ups_active_cnt = 0;
                ups_settle = 0;
            }
        } else {
            ups_active_cnt = 0;
        }
    }
}
