/* exericse 4-14 - Chapter 4 
   create a macro swap(t, x, y) to interchange 
   two values of type t */

#include <stdio.h>
#define swap(t, x, y) { \
	t temp = x; \
	x = y; \
	y = temp; } \

int main()
{
	int i, j;

	i = 10;
	j = 37;
	printf("Before swap:\n%d\t%d\n", i, j);
	swap(int, i, j);
	printf("After swap:\n%d\t%d\n", i, j);
}