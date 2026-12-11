#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes an empty store
 * @st: store to initialize
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * store_add - adds a session at the beginning of the store
 * @st: the store
 * @s: session to add (the store takes ownership on success)
 *
 * Return: 1 on success, 0 on error or if the id already exists
 * (on failure, the caller still owns s and must free it)
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n;

	if (!st || !s || !s->id)
		return (0);

	if (store_get(st, s->id))
	{
		session_destroy(s);
		return (0);
	}
	n = malloc(sizeof(*n));
	if (!n)
	{
		session_destroy(s);
		return (0);
	}

	n->sess = s;
	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: the store
 * @id: id to look for
 *
 * Return: the session (still owned by the store), or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	for (cur = st->head; cur; cur = cur->next)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
	}
	return (NULL);
}

/**
 * store_delete - removes a session from the store
 * @st: the store
 * @id: id of the session to remove
 * @out: if not NULL, receives the session and the caller becomes
 * its owner; if NULL, the session is destroyed
 *
 * Return: 1 if a session was removed, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (out)
		*out = NULL;

	if (!st || !id)
		return (0);

	prev = NULL;
	for (cur = st->head; cur; prev = cur, cur = cur->next)
	{
		if (cur->sess && cur->sess->id &&
		    strcmp(cur->sess->id, id) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			free(cur);
			return (1);
		}
	}
	return (0);
}

/**
 * store_destroy - frees every node and every session of the store
 * @st: the store
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	while (cur)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
		cur = next;
	}
	st->head = NULL;
}
