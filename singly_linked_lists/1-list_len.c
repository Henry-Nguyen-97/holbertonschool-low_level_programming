#include "lists.h"

/**
* list_len - Get number of elements (nodes)
* @h: Pointer to head node
*
* Return: Number of nodes
*/
size_t list_len(const list_t *h)
{
	const list_t *current;
	size_t count;

	current = h;
	count = 0;
	while (current)
	{
		current = current->next;
		count++;
	}
	return (count);
}
