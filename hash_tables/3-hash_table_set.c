#include "hash_tables.h"

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table to add or update the key/value in
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, can be an empty string
 *
 * Return: 1 on success, 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int i;
	hash_node_t * node;

	if (!ht || !key || *key == '\0' || !value)
		return (0);
	i = key_index((const unsigned char *)key, ht->size);
	node = ht->array[i];
	while (node)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = strdup((const char *)value);
			if (!node->value)
				return (0);
			return (1);
		}
		node = node->next;
	}
	node = malloc(sizeof(hash_node_t));
	if (!node)
		return (0);
	node->key = strdup(key);
	if (!(node->key))
	{
		free(node);
		return (0);
	}
	node->value = strdup(value);
	if (!(node->value))
	{
		free(node->key);
		free(node);
		return (0);
	}
	node->next = ht->array[i];
	ht->array[i] = node;
	return (1);
}
