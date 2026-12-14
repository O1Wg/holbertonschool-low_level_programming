#include "main.h"

/**
 * sqrt_helper - looks for the natural square root of n, starting at guess
 * @n: number to find the square root of
 * @guess: current candidate for the square root
 *
 * Return: the natural square root of n, or -1 if there is none
 */
static int sqrt_helper(int n, int guess)
{
	if (guess > n / guess)
		return (-1);
	if (guess == n / guess && n % guess == 0)
		return (guess);
	return (sqrt_helper(n, guess + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: number to find the square root of
 *
 * Return: the natural square root of n, or -1 if there is none
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n == 0)
		return (0);
	return (sqrt_helper(n, 1));
}
