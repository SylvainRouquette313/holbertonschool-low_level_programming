#include "hash_tables.h"

/**
 * find_node - searches a list for a node with a given key
 * @node: first node of the list
 * @key: key to look for
 *
 * Return: pointer to the node, or NULL if the key is not found
 */
static hash_node_t *find_node(hash_node_t *node, const char *key)
{
	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
			return (node);
		node = node->next;
	}

	return (NULL);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key (cannot be an empty string)
 * @value: the value associated with the key (duplicated)
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	char *dup;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);

	dup = strdup(value);
	if (dup == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = find_node(ht->array[index], key);
	if (node != NULL)
	{
		free(node->value);
		node->value = dup;
		return (1);
	}

		node = malloc(sizeof(hash_node_t));
	if (node == NULL)
	{
		free(dup);
		return (0);
	}

	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		free(dup);
		return (0);
	}

	node->value = dup;
	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}
