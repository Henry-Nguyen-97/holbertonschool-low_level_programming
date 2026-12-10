#include "hash_tables.h"

/**
 * hash_table_create - creates a hash table
 * @size: size of the array
 *
 * Return: pointer to the newly created hash table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	unsigned long int i;
	hash_table_t *hash_table; /* Declare the table of type hash_table_t */

	hash_table = malloc(sizeof(hash_table_t)); /* Allocate memory, the hash_table_t already hold needed elements, so allocate sizeof the type auto get the sizeof all elements */
	if (!hash_table)
		return (NULL);

	hash_table->array = malloc(size * sizeof(hash_node_t *)); /* Allocate memory for the array in the table. The array cell counts (size) == input size. Each cell in the array also hold 1 pointer that point to the linked list */
	if (!(hash_table->array))
	{
		free(hash_table);
		return (NULL);
	}

	i = 0;
	hash_table->size = size; /* ini the table size == input size == array cell counts (size) */
	while (i < size)
	{
		hash_table->array[i] = NULL; /* All cells hold NULL */
		i++;
	}
	return (hash_table);
}
