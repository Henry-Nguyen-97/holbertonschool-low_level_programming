#include "hash_tables.h"

/**
 * hash_table_get - retrieves a value associated with a key
 * @ht: the hash table to look into
 * @key: the key to look for
 *
 * Return: the value associated with the key, or NULL if not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int i;
	hash_node_t *node;

	if (!ht || !key || *key == '\0')
		return (NULL);
	i = key_index((const unsigned char *) key, ht->size); /* Get index */
	node = ht->array[i];
	while (node) /* Walk through nodes at index to find match and return value*/
	{
		if (strcmp(node->key, key) == 0)
		{
			return (node->value);
		}
		node = node->next;
	}
	return (NULL); /* If no match found, return NULL */
}
