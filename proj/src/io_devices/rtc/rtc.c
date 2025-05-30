#include "rtc.h"
#include "constants.h"
#include <lcom/lcf.h>

uint8_t rtc_read_reg(uint8_t reg) {
    sys_outb(RTC_ADDR_REG, reg);
    uint32_t data;
    sys_inb(RTC_DATA_REG, &data);
    return (uint8_t)data;
}

 uint8_t bcd_to_bin(uint8_t val) {
    return ((val >> 4) * 10) + (val & 0x0F);
}


void wait_valid_rtc() {
    while (rtc_read_reg(RTC_REG_A) & RTC_UIP);
}

int rtc_read(rtc_time_t *time) {
    if (!time) return 1;

    wait_valid_rtc();

    time->seconds = bcd_to_bin(rtc_read_reg(RTC_SECONDS));
    time->minutes = bcd_to_bin(rtc_read_reg(RTC_MINUTES));
    time->hours   = bcd_to_bin(rtc_read_reg(RTC_HOURS));
    time->day     = bcd_to_bin(rtc_read_reg(RTC_DAY));
    time->month   = bcd_to_bin(rtc_read_reg(RTC_MONTH));
    time->year    = bcd_to_bin(rtc_read_reg(RTC_YEAR));
    return 0;
}

// void rtc_format_datetime(const rtc_time_t *time, char *buf, size_t bufsize) {
//     snprintf(buf, bufsize, "%02d/%02d/20%02d %02d:%02d:%02d",
//              time->day, time->month, time->year,
//              time->hours, time->minutes, time->seconds);
// }
