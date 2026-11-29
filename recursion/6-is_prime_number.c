#include "main.h"

/**
 * check_divisor - Checks whether n has a divisor from divisor upwards
 * @n: Number to find the root of
 * @num: Current divisor
 *
 * Return: 1 if no divisor is found, 0 otherwise
 */
int check_divisor(int n, int num)
{
	if (num > n / num)
	{
		return (1);
	}
	else if (n % num == 0)
	{
		return (0);
	}

	return (check_divisor(n, num + 1));
}

/**
 * is_prime_number - Checks if a number is prime
 * @n: Input number
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n <= 1)
	{
		return (0);
	}

	return (check_divisor(n, 2));
}
