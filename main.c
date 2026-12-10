#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "McodeMod.h"

int main(int argc, char *argv[]) {
    char *word = NULL;
    int opt;

    while ((opt = getopt(argc, argv, "w:")) != -1) {
        switch (opt) {
            case 'w':
                word = optarg;
                break;
            default:
                fprintf(stderr, "Usage: %s -w <word>\n", argv[0]);
                return EXIT_FAILURE;
        }
    }

    if (!word) {
        fprintf(stderr, "Error: Missing word argument.\nUsage: %s -w <word>\n", argv[0]);
        return EXIT_FAILURE;
    }

    init_led();
    printf("Flashing '%s' in Morse code on USR3 LED...\n", word);
    flash_word(word);
    cleanup_led();

    return EXIT_SUCCESS;
}
