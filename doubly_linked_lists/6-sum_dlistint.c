#include "lists.h"

/**
 * sum_dlistint - returns the sum of all data
 * @head: pointer to the node
 *
 * Return: 0 or the sum of the data
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}
	return (sum);
}
