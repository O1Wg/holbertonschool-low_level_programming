#include "main.h"

/**
 * print_chessboard - prints the chessboard
 * @a: pointer to the rows of an 8x8 board
 *
 * Return: Nothing.
 */
void print_chessboard(char (*a)[8])
{
	int row, col;

	for (row = 0; row < 8; row++)
	{
		for (col = 0; col < 8; col++)
			_putchar(a[row][col]);
		_putchar('\n');
	}
}
