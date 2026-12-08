#include "lists.h"

int delete_dnodeint_at_index/* For betty */(dlistint_t **head, unsigned int index)
{
	dlistint_t *current;
	unsigned int i;

	if (!head || !(*head)) /*Read outside in, if outside is null, can't read inside to do inside out */
		return (-1);

	current = *head;
	i = 0;
	if (index == 0 && current->next)
	{
		current->next->prev = NULL;
		*head = current->next;
		free(current);
		return (1);
	}
	else if (index == 0 && !(current->next))
	{
		*head = NULL;
		free(current);
		return(1);
	}
	while (current->next)
	{
		if (i == index)
		{
			current->prev->next = current->next;
			current->next->prev = current->prev;
			free(current);
			return (1);
		}
		current = current->next;
		i++;
	}
	if (i == index)
	{
		current->prev->next = NULL;
		free(current);
		return (1);
	}
	return (-1);
}
