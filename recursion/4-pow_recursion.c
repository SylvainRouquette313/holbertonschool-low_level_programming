#include "main.h"

/**
 * _pow_recursion - function that returns x to the power of y
 * @x: the value of an integer
 * @y: the power of x value
 *
 * Return: x power of y
 */
int _pow_recursion(int x, int y)
{
	if (y < 0)
		return (-1);
	if (y == 0)
		return (1);
	return (x * _pow_recursion(x, y - 1));
}
