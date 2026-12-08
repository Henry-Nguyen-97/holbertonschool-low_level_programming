#include "lists.h"

/**
 * add_dnodeint - adds a new node at the beginning of a dlistint_t list
 * @head: address of the pointer to the first node of the list
 * @n: integer to store in the new node
 *
 * Return: the address of the new node, or NULL if it failed
 */
dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	/* new_node: a pointer (*) to one node, the address malloc gives us */
	dlistint_t *new_node;

	/* head (**): &head from main; NULL means nothing to update */
	if (!head)
	{
		return (NULL);
	}

	new_node = malloc(sizeof(dlistint_t));
	if (!new_node)
	{
		return (NULL);
	}

	/* *head: main's head, the first node pointer; NULL = empty list */
	if (!(*head))
	{
		new_node->n = n;
		new_node->prev = NULL;
		new_node->next = NULL;
		/* Writing through *head changes main's head, not a copy */
		*head = new_node;
		return (new_node);
	}
	else
	{
		new_node->n = n;
		new_node->prev = NULL;
		/* *head: the old first node, now after new_node */
		new_node->next = *head;
		/* (*head)->prev: the old first node's prev */
		(*head)->prev = new_node;
		/* main's head now points to new_node, the new first node */
		*head = new_node;
		return (new_node);
	}
}
