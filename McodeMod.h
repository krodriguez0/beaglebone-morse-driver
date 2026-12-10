#ifndef MCODEMOD_H
#define MCODEMOD_H

#define UNIT_TIME_US 200000

char *mcodestring(int asciicode);
void init_led(void);
void cleanup_led(void);
void flash_word(const char *word);

#endif
