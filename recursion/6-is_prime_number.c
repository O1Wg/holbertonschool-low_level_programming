#include "main.h"

/**
 * check_prime - tries to divide n by d and the numbers above it
 * @n: the number
 * @d: the divisor to try
 *
 * Return: 1 if n is prime, 0 if not
 */
int check_prime(int n, int d)
{
	if (d > n / d)
		return (1);
	if (n % d == 0)
		return (0);
	return (check_prime(n, d + 1));
}

/**
 * is_prime_number - checks if a number is prime
 * @n: the number
 *
 * Return: 1 if n is prime, 0 if not
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (check_prime(n, 2));
}
