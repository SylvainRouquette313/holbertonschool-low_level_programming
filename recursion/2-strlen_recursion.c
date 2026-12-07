#include "main.h"

/**
 * _strlen_recursion - function that return the length of a string
 * @s: pointer to caracter
 *
 * Return: the length of string
 */
int _strlen_recursion(char *s)
{
	if (*s == '\0')
		return (0);
	return (_strlen_recursion(s + 1) + 1);
}
