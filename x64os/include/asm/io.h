#ifndef ZIYA_OSKERNEL_TEACH_IO_H
#define ZIYA_OSKERNEL_TEACH_IO_H

char in_byte(int port);
short in_word(int port);

void out_byte(int port, int y);
void out_word(int port, int y);

#endif