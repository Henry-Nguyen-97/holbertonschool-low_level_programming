#include "main.h"

/**
 * close_fd - closes a file descriptor and checks for errors
 * @fd: the file descriptor to close
 *
 * Description: if close fails, prints an error message to the
 * POSIX standard error and exits with code 100
 */
void close_fd(int fd)
{
	int c;

	c = close(fd);
	if (c == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * error_97 - prints the usage message and exits with code 97
 *
 * Description: prints the message to the POSIX standard error
 */
void error_97(void)
{
	dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
	exit(97);
}

/**
 * error_98 - prints a read error message and exits with code 98
 * @filename: name of the file that could not be read
 *
 * Description: prints the message to the POSIX standard error
 */
void error_98(char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
	exit(98);
}

/**
 * error_99 - prints a write error message and exits with code 99
 * @filename: name of the file that could not be written to
 *
 * Description: prints the message to the POSIX standard error
 */
void error_99(char *filename)
{
	dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
	exit(99);
}

/**
 * main - copies the content of a file to another file
 * @ac: number of arguments
 * @av: array of arguments (av[1] is file_from, av[2] is file_to)
 *
 * Return: 0 on success; exits with 97, 98, 99 or 100 on error
 */
int main(int ac, char **av)
{
	int fd_f, fd_t, r, w;
	char str[1024];

	if (ac != 3)
		error_97();
	fd_f = open(av[1], O_RDONLY);
	if (fd_f == -1)
		error_98(av[1]);
	fd_t = open(av[2], O_WRONLY | O_CREAT | O_TRUNC,
	S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
	if (fd_t == -1)
		error_99(av[2]);
	while (1)
	{
		r = read(fd_f, str, 1024);
		if (r == 0)
		{
			break;
		}	
		if (r == -1)
			error_98(av[1]);
		w = write(fd_t, str, r);
		if (w != r)
			error_99(av[2]);
	}
	close_fd(fd_f);
	close_fd(fd_t);
	return (0);
}
