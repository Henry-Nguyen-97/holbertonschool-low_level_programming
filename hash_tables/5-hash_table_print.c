#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table to print
 *
 * Description: prints key/value pairs in array order, then list order.
 * Prints nothing if ht is NULL.
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *node;
	int printed;

	if (!ht)
		return;
	printf("{");
	i = 0;
	printed = 0;
	while (i < ht->size)
	{
		node = ht->array[i];
		while (node)
		{
			if (printed)
				printf(", ");
			printf("'%s': '%s'", node->key, node->value);
			printed = 1;
			node = node->next;
		}
		i++;
	}
	printf("}\n");
}
