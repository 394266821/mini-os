#ifndef TB_X64OS_INCLUDE_TIME_H
#define TB_X64OS_INCLUDE_TIME_H

typedef struct tm{
    u8 tm_sec;
    u8 tm_min;
    u8 tm_hour;
    u8 tm_wday;
    u8 tm_mday;
    u8 tm_mon;
    u8 tm_year;
    u8 tm_yday;
    char tm_isdst;
}tm;

void time_init(void);

#endif