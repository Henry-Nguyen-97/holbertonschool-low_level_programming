#include "lists.h"

/**
 * dlistint_len - returns the number of elements in a dlistint_t list
 * @h: pointer to the head of the list
 *
 * Return: the number of nodes in the list
 */
size_t dlistint_len(const dlistint_t *h)
{
	const dlistint_t *current;
	size_t count;

	if (!h)
	{
		return (0);
	}

	current = h;
	count = 1;
	while (current->next)
	{
		count++;
		current = current->next;
	}
	return (count);
}
