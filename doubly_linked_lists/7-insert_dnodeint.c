#include "lists.h"
/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: address of the pointer to the first node of the list
 * @idx: index where the new node should be added, starting from 0
 * @n: integer to store in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new_n, *current_n;
	unsigned int i;

	if (!h)
		return (NULL);
	new_n = malloc(sizeof(dlistint_t));
	if (!new_n)
		return (NULL);
	current_n = *h;
	i = 0;
	if (idx == 0)
	{
		free(new_n);
		return (add_dnodeint(h, n));
	}
	while (current_n)
	{
		if (i == idx)
		{
			current_n->prev->next = new_n;
			new_n->next = current_n;
			new_n->prev = current_n->prev;
			new_n->n = n;
			current_n->prev = new_n;
			return (new_n);
		}
		i++;
		current_n = current_n->next;
	}
	if (i == idx)
	{
		free(new_n);
		return (add_dnodeint_end(h, n));
	}
	free(new_n);
	return (NULL);
}
