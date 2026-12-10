#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a new session with its own copies of id and data
 * @id: session identifier string to copy
 * @uid: user id
 * @data: bytes to copy into the session
 * @data_len: number of bytes in data
 *
 * Return: pointer to the new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	s->id = strdup(id); /* Change from s->id = id */
	if (!s->id)
	{
		free(s);
		return NULL;
	}

	s->uid = uid;

	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			free(s->id); /* Add free allocated mem */
			free(s); /* Add free allocated mem */
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	} else {
		s->data = NULL;
		s->data_len = 0;
	}

	return s;
}

/**
 * session_set_data - replaces a session's data with a copy of new data
 * @s: session to update
 * @data: new bytes to copy into the session
 * @data_len: number of bytes in data (0 frees the current data)
 *
 * Return: 1 on success, 0 on failure (session left unchanged)
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	tmp = (unsigned char *)realloc(s->data, data_len);

	if (!tmp) { /* Change from !s->data */
		/* Remove s->data_len = 0; */
		return 0;
	}
	s->data = tmp;

	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

/**
 * session_destroy - frees a session and all memory it owns
 * @s: session to destroy (may be NULL)
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);

	free(s->data);
	free(s);
}
