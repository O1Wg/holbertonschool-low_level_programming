#include <stdio.h>

/**
 * is_palindrome - checks if a number reads the same both ways
 * @n: the number to check
 *
 * Return: 1 if n is a palindrome, 0 otherwise
 */
int is_palindrome(int n)
{
	int reversed = 0, copy = n;

	while (copy > 0)
	{
		reversed = reversed * 10 + copy % 10;
		copy /= 10;
	}

	return (reversed == n);
}

/**
 * main - finds the largest palindrome made from two 3-digit numbers
 *
 * Return: Always 0
 */
int main(void)
{
	int a, b, product, best = 0;

	for (a = 100; a < 1000; a++)
	{
		for (b = a; b < 1000; b++)
		{
			product = a * b;
			if (product > best && is_palindrome(product))
				best = product;
		}
	}

	printf("%d", best);
	return (0);
}
