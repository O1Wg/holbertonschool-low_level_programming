#include <stdio.h>

void tortoise_speaks(void) __attribute__((constructor));

/**
 * tortoise_speaks - the tortoise gets the last word before main starts
 */
void tortoise_speaks(void) 
{
	printf("You're beat! and yet, you must allow, \n"
			"I bore my house upon my back!\n");
}
