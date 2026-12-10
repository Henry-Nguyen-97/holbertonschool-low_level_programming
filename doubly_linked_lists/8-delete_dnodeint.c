#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes the node at a given index of a list
 * @head: address of the pointer to the first node of the list
 * @index: index of the node to delete, starting from 0
 *
 * Return: 1 if it succeeded, -1 if it failed
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *current;
	unsigned int i;

	if (!head || !(*head))
		return (-1);

	current = *head;
	i = 0;
	if (index == 0 && current->next) /* Delete 1st node when there are other nodes behind it */
	{
		current->next->prev = NULL;
		*head = current->next;
		free(current);
		return (1);
	}
	else if (index == 0 && !(current->next)) /* Delete the only node */
	{
		*head = NULL;
		free(current);
		return (1);
	}
	while (current->next) /* Move to last node if not reach index */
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
