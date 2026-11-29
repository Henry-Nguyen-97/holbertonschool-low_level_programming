#include "main.h"

/**
* _pow_recursion - Find power of number using recursion
* @x: Input number
* @y: Input power
*
* ReturnL -1 if y < 0, 1 if y == 0, result otherwise
*/
int _pow_recursion/* for betty */(int x, int y)
{

	if (y < 0)
	{
		return (-1);
	}
	else if (y == 0)
	{
		return (1);
	}

	return (x * _pow_recursion(x, y - 1));
}
