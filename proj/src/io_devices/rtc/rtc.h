#ifndef _RTC_H_
#define _RTC_H_

#include <minix/sysutil.h>
#include <stdint.h>

typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint8_t day;
  uint8_t month;
  uint8_t year;
} rtc_info;


#include <stdint.h>

typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} rtc_time_t;

uint8_t bcd_to_bin(uint8_t val);
uint8_t rtc_read_reg(uint8_t reg);
void wait_valid_rtc();
int rtc_read(rtc_time_t *time);
void draw_rtc_time_static(int start_x, int start_y);


#endif
