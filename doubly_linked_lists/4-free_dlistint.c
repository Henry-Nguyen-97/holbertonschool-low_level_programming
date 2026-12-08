#include "lists.h"

void free_dlistint(dlistint_t *head)
{
	dlistint_t *current, *temp;

	current = head;
	while (current)
	{
		temp = current->next;
		free(current);
		current = temp;
	}
}
