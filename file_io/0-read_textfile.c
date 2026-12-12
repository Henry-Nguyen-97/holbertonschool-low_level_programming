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

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);
	str = malloc(letters);
	if (!str)
	{
		close(fd);
		return (0);
	}
	 r = read(fd, str, letters);
	if (r == -1)
	{
		close(fd);
		free(str);
		return (0);
	}
	w = write(STDOUT_FILENO, str, r);
	if (w != r)
	{
		close(fd);
		free(str);
		return(0);
	}
	close(fd);
	free(str);
	return (r);
}
