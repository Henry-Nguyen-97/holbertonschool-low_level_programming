#include "main.h"

/**
 * append_text_to_file - appends text at the end of a file
 * @filename: name of the file
 * @text_content: NULL terminated string to add at the end of the file
 *
 * Description: the file is not created if it does not exist.
 * If text_content is NULL, nothing is added to the file.
 *
 * Return: 1 on success, -1 on failure (filename is NULL, the file
 * does not exist, no write permission, or write fails)
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int fd;
	ssize_t len, w;

	if (!filename)
		return (-1);
	fd = open(filename, O_WRONLY | O_APPEND);
	if (fd == -1)
		return (-1);
	if (!text_content)
	{
		close(fd);
		return (1);
	}
	len = 0;
	while (text_content[len])
	{
		len++;
	}
	w = write(fd, text_content, len);
	if (w < len)
	{
		close(fd);
		return (-1);
	}
	close(fd);
	return (1);
}
