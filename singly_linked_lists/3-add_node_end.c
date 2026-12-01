#include "lists.h"

/**
* add_node_end - adds a new node at the end of a list_t list
* @head: double pointer to the head of the list
* @str: string to duplicate into the new node
*
* Return: address of the new node, or NULL if it failed
*/
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new_node, *current_node;
	unsigned int len;

	if (!head || !str)
	{
		return (NULL);
	}

	len = 0;
	while (str[len])
	{
		len++;
	}

	new_node = malloc(sizeof(list_t));
	if (!new_node)
	{
		return (NULL);
	}

	new_node->str = strdup(str);
	if (!new_node->str)
	{
		free(new_node);
		return (NULL);
	}

	new_node->len = len;
	new_node->next = NULL;

	if (!(*head))
	{
		*head = new_node;
		return (new_node);
	}

	current_node = *head;
	while (current_node->next)
	{
		current_node = current_node->next;
	}

	current_node->next = new_node;
	return (new_node);
}
