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
<<<<<<< HEAD

=======
>>>>>>> 33dda69ff4e1788c5976b3e4cecd62f84c588cb5
