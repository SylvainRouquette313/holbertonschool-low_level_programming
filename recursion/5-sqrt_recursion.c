#include "main.h"

/**
 * _sqrt_from - function that return r
 * @n: number to square root
 * @r: number to test
 *
 * Return: r or -1
 */
int _sqrt_from(int r, int n)
{
	if ((r * r) == n)
		return (r);
	if ((r * r) > n)
		return (-1);
	return (_sqrt_from(r + 1, n));
}
/**
 * _sqrt_recursion - function that return square root of number
 * @n: number to square root
 *
 * Return: the square root or -1
 */
int _sqrt_recursion(int n)
{
	return (_sqrt_from(0, n));
}
