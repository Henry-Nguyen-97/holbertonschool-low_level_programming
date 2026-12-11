#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}

/**
 * store_add - adds a session to the store, taking ownership of it
 * @st: store to add to
 * @s: session to add; destroyed if it cannot be added
 *
 * Return: 1 on success, 0 on failure (invalid input, duplicate id,
 * or allocation failure)
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!st || !s || !s->id) {
	/* Session was created, need destroyed when fail */
		session_destroy(s); /* To free mem */
		return 0;
	}
	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s); /* Free mem */
			return 0;
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n) {
		session_destroy(s); /* Free mem */
		return 0;
	}

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
		cur = cur->next;
	}
	return NULL;
}

/**
 * store_delete - removes a session from the store by id
 * @st: store to delete from
 * @id: id of the session to remove
 * @out: if not NULL, receives the removed session and the caller
 * takes ownership of it; if NULL, the session is destroyed
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (!st || !id)
		return 0;

	prev = NULL;
	cur = st->head;

	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			if (out)
				*out = cur->sess;
			else
			/* Add else: otherwise *out would point */
			/* to memory freed right after it */
				session_destroy(cur->sess);
			free(cur);
			return 1;
		}
		prev = cur;
		cur = cur->next;
	}

	return 0;
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	while (cur) {
		next = cur->next;

		session_destroy(cur->sess);

		free(cur);

		cur = next;
	}
	st->head = NULL;
}
