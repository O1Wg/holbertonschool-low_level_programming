#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes an empty store
 * @st: the store
 */
void store_init(store_t *st)
{
	if (st != NULL)
		st->head = NULL;
}

/**
 * node_create - creates a list node for a session
 * @s: the session
 *
 * Return: new node, or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n;

	n = malloc(sizeof(*n));
	if (n == NULL)
		return (NULL);
	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - adds a session at the head of the store
 * @st: the store
 * @s: the session, the store takes ownership even when this fails
 *
 * Return: 1 on success, 0 on failure (s is destroyed on failure)
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (s == NULL)
		return (0);
	if (st == NULL || s->id == NULL)
	{
		session_destroy(s);
		return (0);
	}

	for (cur = st->head; cur != NULL; cur = cur->next)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
			strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
	}

	n = node_create(s);
	if (n == NULL)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: the store
 * @id: the session id
 *
 * Return: the session, or NULL if not found
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (st == NULL || id == NULL)
		return (NULL);

	for (cur = st->head; cur != NULL; cur = cur->next)
	{
		if (cur->sess != NULL && cur->sess->id != NULL &&
			strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
	}
	return (NULL);
}

/**
 * store_delete - removes a session from the store
 * @st: the store
 * @id: the session id
 * @out: if not NULL, receives the session and the caller owns it;
 *       if NULL, the session is destroyed
 *
 * Return: 1 if removed, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	if (out != NULL)
		*out = NULL;
	if (st == NULL || id == NULL)
		return (0);

	prev = NULL;
	for (cur = st->head; cur != NULL; prev = cur, cur = cur->next)
	{
		if (cur->sess == NULL || cur->sess->id == NULL ||
			strcmp(cur->sess->id, id) != 0)
			continue;
		if (prev != NULL)
			prev->next = cur->next;
		else
			st->head = cur->next;

		if (out != NULL)
			*out = cur->sess;
		else
			session_destroy(cur->sess);
		free(cur);
		return (1);
	}
	return (0);
}

/**
 * store_destroy - destroys every session and node, leaves the store empty
 * @st: the store
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (st == NULL)
		return;

	cur = st->head;
	while (cur != NULL)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
		cur = next;
	}
	st->head = NULL;
}
