#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#define RTC_IRQ       8
#define RTC_ADDR_REG  0x70
#define RTC_DATA_REG  0x71


#define RTC_SECONDS     0x00
#define RTC_MINUTES     0x02
#define RTC_HOURS       0x04
#define RTC_DAY         0x07
#define RTC_MONTH       0x08
#define RTC_YEAR        0x09
#define RTC_REG_A       0x0A
#define RTC_REG_B       0x0B

#define RTC_UIP         BIT(7)

#endif
