#include "main.h"

/**
 * guess - Tests guesses for the natural square root
 * @n: Number to find the root of
 * @num: Current guess number
 *
 * Return: The square root, or -1 if there is none
 */
int guess(int n, int num)
{
	if (num > n / num)
	{
		return (-1);
	}
	else if (num * num == n)
	{
		return (num);
	}

	return (guess(n, num + 1));
}

/**
 * _sqrt_recursion - Finds the natural square root of a number
 * @n: Input number
 *
 * Return: The square root, or -1 if n has no natural square root
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
	{
		return (-1);
	}
	else if (n == 0)
	{
		return (0);
	}

	return (guess(n, 1));
}
