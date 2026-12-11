#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a session that owns copies of id and data
 * @id: session id, copied
 * @uid: user id
 * @data: session data, copied (may be NULL when data_len is 0)
 * @data_len: length of data
 *
 * Return: new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
	const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (id == NULL || (data == NULL && data_len > 0))
		return (NULL);

	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);

	s->id = malloc(strlen(id) + 1);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	strcpy(s->id, id);
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return (s);
}

/**
 * session_set_data - replaces the data of a session
 * @s: the session
 * @data: new data, copied
 * @data_len: length of the new data, 0 clears the data
 *
 * Return: 1 on success, 0 on failure (old data is kept on failure)
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (s == NULL || (data == NULL && data_len > 0))
		return (0);

	if (data_len == 0)
	{
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return (1);
	}

	tmp = malloc(data_len);
	if (tmp == NULL)
		return (0);
	memcpy(tmp, data, data_len);

	free(s->data);
	s->data = tmp;
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - frees a session and everything it owns
 * @s: the session
 */
void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
