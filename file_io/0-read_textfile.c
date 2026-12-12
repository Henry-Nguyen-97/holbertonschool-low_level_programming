#include "main.h"

/**
 * read_textfile - reads a text file and prints it to the POSIX standard output
 * @filename: name of the file to read
 * @letters: number of letters to read and print
 *
 * Return: the actual number of letters read and printed,
 * or 0 if filename is NULL, the file can't be opened or read,
 * or write fails or writes fewer bytes than expected
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char *str;
	ssize_t r, w;

	if (!filename)
		return (0);

	fd = open(filename, O_RDONLY); /* open the file, store return file descriptor value in fd*/
	if (fd == -1) /* Check if fail */
		return (0);
	str = malloc(letters);
	if (!str)
	{
		close(fd); /* Close opened file when malloc fail */
		return (0);
	}
	 r = read(fd, str, letters); /* Read content of opened file up to a certain bytes (letters), store it in str, store return bytes count in r */
	if (r == -1) /* Check if fail */
	{
		close(fd);
		free(str);
		return (0);
	}
	w = write(STDOUT_FILENO, str, r); /* write up to r bytes of str to std out put (1 - terminal), return bytes count */
	if (w != r) /* Check if bytes written == bytes read, if not equal also mean fail so no need to check for fail */
	{
		close(fd);
		free(str);
		return (0);
	}
	close(fd);
	free(str);
	return (r);
}
