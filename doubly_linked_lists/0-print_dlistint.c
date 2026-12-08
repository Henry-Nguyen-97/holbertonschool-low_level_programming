#include "lists.h"

/**
 * print_dlistint - prints all the elements of a dlistint_t list
 * @h: pointer to the head of the list
 *
 * Return: the number of nodes in the list
 */
size_t print_dlistint(const dlistint_t *h)
{
	const dlistint_t *current;
	size_t count;

	current = h;
	count = 0;
	while (current)
	{
		/**
		* No need to check for unini current->n. It can't be check cause a gabage n still has an int value.
		* printf would just print that garbage value or something else depending the situation.
		*/
		printf("%d\n", current->n);
		current = current->next;
		count++;
	}
	return (count);
}
