#include "main.h"

/**
 * is_prime - function that return r or 1
 * @n: number to test
 * @r: number to test with n
 *
 * Return: 0 or 1
 */
int is_prime(int r, int n)
{
	if (r == n)
		return (1);
	if ((n % r) == 0)
		return (0);
	return (is_prime(r + 1, n));
}

/**
 * is_prime_number - function that return a prime number
 * @n: number to test
 *
 * Return: 0 or prime number
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	return (is_prime(2, n));
}
