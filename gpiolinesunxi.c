#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/**
 * gpiolinesunxi - Convert F1c200s pin name to GPIO line number
 *
 * Usage: gpiolinesunxi <PIN_NAME>
 * Ex.
 *     gpiolinesunxi PA6    # Output: 6
 *     gpiolinesunxi A6     # Output: 6
 *
 * Formula: 32 × pin_group_serial_number + pin_sub_number = gpio_line_number
 *l
 * Pin groups:
 *     PA/A = 0, PB/B = 1, PC/C = 2, PD/D = 3, PE/E = 4, PF/F = 5, etc.
 */

int parse_pin(const char *pin_name, char *group_letter, int *pin_number)
{
    if (pin_name == NULL || strlen(pin_name) < 2) {
        return -1;
    }

    char upper_name[64];
    int len = strlen(pin_name);
    if (len >= (int)sizeof(upper_name)) {
        return -1;
    }

    for (int i = 0; i <= len; i++) {
        upper_name[i] = toupper((unsigned char)pin_name[i]);
    }

    int offset = 0;

    if (upper_name[0] == 'P') {
        offset = 1;
    }

    if (offset >= (int)strlen(upper_name)) {
        return -1;
    }

    char letter = upper_name[offset];
    if (letter < 'A' || letter > 'Z') {
        return -1;
    }

    char *endptr;
    int number = strtol(&upper_name[offset + 1], &endptr, 10);

    if (endptr == &upper_name[offset + 1] || *endptr != '\0') {
        return -1;
    }

    *group_letter = letter;
    *pin_number = number;

    return 0;
}

int letter_to_serial(char letter)
{
    return letter - 'A';
}

int calculate_gpio_line(const char *pin_name, int *gpio_line)
{
    char group_letter;
    int pin_number;

    if (parse_pin(pin_name, &group_letter, &pin_number) != 0) {
        return -1;
    }

    int group_serial = letter_to_serial(group_letter);
    *gpio_line = 32 * group_serial + pin_number;

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: gpiolinesunxi <PIN_NAME ex. PA6 or A6>\n");
        return 1;
    }

    const char *pin_name = argv[1];
    int gpio_line;

    if (calculate_gpio_line(pin_name, &gpio_line) != 0) {
        fprintf(stderr, "Error: Invalid pin name '%s', expecting Pxx or xx\n", pin_name);
        return 1;
    }

    printf("%d\n", gpio_line);
    return 0;
}
