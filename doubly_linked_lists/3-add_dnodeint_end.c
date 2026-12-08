#include "lists.h"

/**
 * add_dnodeint_end - adds a new node at the end of a dlistint_t list
 * @head: address of the pointer to the first node of the list
 * @n: integer to store in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new_node, *current_node;

	if (!head)
	{
		return (NULL);
	}

	new_node = malloc(sizeof(dlistint_t));
	if (!new_node)
	{
		return (NULL);
	}

	if (!(*head))
	{
		new_node->n = n;
		new_node->prev = NULL;
		new_node->next = NULL;
		*head = new_node;
		return (new_node);
	}

	current_node = *head;  /* current-node don't need malloc cause it's a walker and not a new node */
	while ((current_node->next))
	{
		current_node = current_node->next;
	}
	new_node->n = n;
	new_node->prev = current_node;
	new_node->next = NULL;
	current_node->next = new_node;
	return (new_node);
}
