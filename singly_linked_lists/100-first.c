#include <stdio.h>

void tortoise_speaks(void) __attribute__((constructor));

/**
 * tortoise_speaks - prints a message before main is executed
 */
void tortoise_speaks(void)
{
    printf("You're beat! and yet, you must allow,\n");
    printf("I bore my house upon my back!\n");
}
