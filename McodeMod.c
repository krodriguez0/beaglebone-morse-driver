#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "McodeMod.h"

#define CQ_DEFAULT 0

/* the empty string, followed by 26 letter codes, followed by the 10 numeral codes, followed by the comma,
   period, and question mark.  */
char *morse_code[40] = {"",
".-","-...","-.-.","-..",".","..-.","--.","....","..",".---","-.-",
".-..","--","-.","---",".--.","--.-",".-.","...","-","..-","...-",
".--","-..-","-.--","--..","-----",".----","..---","...--","....-",
".....","-....","--...","---..","----.","--..--","-.-.-.","..--.."};

char *mcodestring(int asciicode)
{
   char *mc;

   if (asciicode > 122)
      mc = morse_code[CQ_DEFAULT];
   else if (asciicode > 96)
      mc = morse_code[asciicode - 96];
   else if (asciicode > 90)
      mc = morse_code[CQ_DEFAULT];
   else if (asciicode > 64)
      mc = morse_code[asciicode - 64];
   else if (asciicode == 63)
      mc = morse_code[39];
   else if (asciicode > 57)
      mc = morse_code[CQ_DEFAULT];
   else if (asciicode > 47)
      mc = morse_code[asciicode - 21];
   else if (asciicode == 46)
      mc = morse_code[38];
   else if (asciicode == 44)
      mc = morse_code[37];
   else
      mc = morse_code[CQ_DEFAULT];
   return mc;
}

#define LED_BRIGHTNESS "/sys/class/leds/beaglebone:green:usr3/brightness"
#define LED_TRIGGER    "/sys/class/leds/beaglebone:green:usr3/trigger"

static void set_led(int state) {
    FILE *fp = fopen(LED_BRIGHTNESS, "w");
    if (fp) {
        fprintf(fp, "%d", state ? 1 : 0);
        fclose(fp);
    }
}

void init_led(void) {
    FILE *fp = fopen(LED_TRIGGER, "w");
    if (fp) {
        fprintf(fp, "none");
        fclose(fp);
    }
    set_led(0);
}

void cleanup_led(void) {
    set_led(0);
}

void flash_word(const char *word) {
    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] == ' ') {
            usleep(4 * UNIT_TIME_US);
            continue;
        }

        char *pattern = mcodestring((int)word[i]);
        if (!pattern || pattern[0] == '\0') continue;

        for (int j = 0; pattern[j] != '\0'; j++) {
            set_led(1);
            if (pattern[j] == '.') {
                usleep(UNIT_TIME_US);
            } else if (pattern[j] == '-') {
                usleep(3 * UNIT_TIME_US);
            }
            set_led(0);
            usleep(UNIT_TIME_US);
        }
        usleep(2 * UNIT_TIME_US);
    }
}
