#include "main.h"

/**
 * create_file - creates a file and writes a string to it
 * @filename: name of the file to create
 * @text_content: NULL terminated string to write to the file
 *
 * Description: the file is created with rw------- permissions;
 * if it already exists, it is truncated and its permissions are kept.
 * If text_content is NULL, an empty file is created.
 *
 * Return: 1 on success, -1 on failure
 */
int create_file(const char *filename, char *text_content)
{
        int fd;
        ssize_t len, w;

        if (!filename)
                return (-1);
        fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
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
