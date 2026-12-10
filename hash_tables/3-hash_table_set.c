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
	hash_node_t *node;

	if (!ht || !key || *key == '\0' || !value)
		return (0);
	i = key_index((const unsigned char *)key, ht->size); /* getting index, type cast input key to match type of key in key_index function */
	/* Check if a node for input key exist to know if updating or adding */
	node = ht->array[i];
	while (node) /* Loop till NULL */
	{
		if (strcmp(node->key, key) == 0) /* If input key exist */
		{
			free(node->value); /* Free old data, value is a pointer and we are overwriting the pointer, not the data itself. Will leak of not free */
			node->value = strdup((const char *)value); /* Overwriting the pointer to point to new data */
			if (!node->value) /* strdup also malloc so check for malloc failure */
				return (0);
			return (1);
		}
		node = node->next;
	}
	/* Not updating so creating a new node */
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
	node->next = ht->array[i]; /* This check for collision, get new node next to point to the current node (ht->array[i]). If current node is NULL then new node point to NULL */
	ht->array[i] = node; /* Make new node be current node */
	return (1);
}
