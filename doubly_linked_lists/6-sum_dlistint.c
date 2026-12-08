#include "lists.h"

/**
 * sum_dlistint - returns the sum of all the data (n) of a dlistint_t list
 * @head: pointer to the first node of the list
 *
 * Return: the sum of all the data, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	dlistint_t *current;
	int n;

	if (!head)
	{
		return (0);
	}

	current = head;
	n = 0;
	while (current)
	{
		n += current->n;
		current = current->next;
	}
	return (n);
}
