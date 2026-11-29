#include "main.h"

/**
* factorial - recursive function that find factorial
* @n: Input number to find factorial of
*
* Return: -1 if n < 0, 1 if n == 0, result of fatorial otherwise
*/
int factorial(int n)
{
	if (n < 0)
	{
		return (-1);
	}
	else if (n == 0)
	{
		return (1);
	}

	return (n * factorial(n - 1));
}
